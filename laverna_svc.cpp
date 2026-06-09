#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sys/wait.h>
#include <sys/system_properties.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sstream>
#include <dirent.h>
#include <sys/resource.h>
#include "laverna_utils.h"

using namespace std;

const vector<string> CONST_PIF_PROPS = {
    "persist.sys.entryhooks_enabled", "persist.sys.pihooks.disable.gms_key_attestation_block",
    "persist.sys.pihooks.disable.gms_props", "persist.sys.pixelprops.gapps",
    "persist.sys.pixelprops.gms", "persist.sys.pixelprops.google",
    "persist.sys.pixelprops.pi", "persist.sys.pp.finsky",
    "persist.sys.pp.gms", "persist.sys.spoof.gms"
};

void hide_static_paths() {
    if (access(SUSFS_BIN.c_str(), X_OK) != 0) return;

    safe_execute_cmd(SUSFS_BIN + " set_sdcard_root_path /sdcard");
    safe_execute_cmd(SUSFS_BIN + " set_android_data_root_path /sdcard/Android/data");

    vector<string> paths = {
        "/sdcard/TWRP", "/sdcard/Fox", "/sdcard/MT2", "/system/addon.d", 
        "/system/*/*gapps*", "/system/*/*lineage*", "/system/*/*arrow*", "/system/*/*crdroid*",
        "/vendor/*/*lineage*", "/vendor/*/*arrow*", "/vendor/*/*crdroid*",
        "/system_ext/*/*lineage*", "/system_ext/*/*arrow*", "/system_ext/*/*crdroid*",
        "/product/*/*lineage*", "/product/*/*arrow*", "/product/*/*crdroid*",
        "/data/adb/lspd", "/data/adb/tricky_store", "/data/adb/zygisksu",
        "/data/adb/modules/hma_oss_zygisk", "/data/adb/modules/laverna",
        "/data/adb/modules/playintegrityfix", "/data/adb/modules/tricky_store",
        "/data/adb/modules/zygisk_lsposed", "/data/adb/modules/zygisksu"
    };
    
    for (const auto& p : paths) {
        safe_execute_cmd("for path in " + p + "; do [ -e \"$path\" ] && " + SUSFS_BIN + " add_sus_path \"$path\"; done");
    }
    safe_execute_cmd(SUSFS_BIN + " hide_sus_mnts_for_all_procs 1");
}

void hide_dynamic_paths() {
    if (access(SUSFS_BIN.c_str(), X_OK) != 0) return;
    
    istringstream pm_stream(exec_cmd("/system/bin/pm list packages -3 | cut -d: -f2"));
    string pkg;
    while (getline(pm_stream, pkg)) {
        trim_string(pkg);
        if (!pkg.empty()) {
            string p_path = "/sdcard/Android/data/" + pkg;
            safe_execute(SUSFS_BIN, {SUSFS_BIN, "add_sus_path", p_path});
        }
    }
}

void apply_system_tweaks(const EnvState& env) {
    string rp_bin = get_resetprop_bin();

    safe_execute_cmd("/system/bin/svc data enable");
    safe_execute_cmd("settings put global device_name \"" + env.d_marketname + "\"");
    safe_execute_cmd("settings put secure bluetooth_name \"" + env.d_marketname + "\"");
    safe_execute_cmd("settings put system bluetooth_name \"" + env.d_marketname + "\"");
    safe_execute_cmd("settings put global device_provisioned 1");
    safe_execute_cmd("settings put secure user_setup_complete 1");
    safe_execute_cmd("settings put global adb_enabled 0");
    safe_execute_cmd("settings put global development_settings_enabled 0");
    
    safe_execute_cmd("settings put global hide_error_dialogs 0");

    for (const auto& fip : CONST_PIF_PROPS) {
        safe_execute_cmd(rp_bin + " -p --delete \"" + fip + "\"");
    }
    
    safe_execute_cmd(rp_bin + " -p --delete persist.vendor.camera.model");
    safe_execute_cmd(rp_bin + " -p persist.vendor.camera.model \"" + env.d_marketname + "\"");
    
    safe_execute_cmd(rp_bin + " -p --delete persist.sys.boot.reason.history");
    safe_execute_cmd(rp_bin + " -p --delete sys.boot.reason.last");

    vector<string> final_br = {"ro.boot.bootreason", "ro.bootreason", "sys.boot.reason", "persist.sys.boot.reason"};
    for (const auto& fbr : final_br) safe_execute_cmd(rp_bin + " -n " + fbr + " \"" + env.rnd_reason + "\"");
    
    safe_execute_cmd("sysctl -w net.ipv4.ip_default_ttl=64");
    if (access("/proc/sys/vm/swappiness", F_OK) == 0) {
        int rnd_swap = gen_random_int(60, 100);
        safe_execute_cmd("sysctl -w vm.swappiness=" + to_string(rnd_swap));
    }
}

bool wait_for_boot(int max_wait_sec = 360) {
    int elapsed = 0;
    char boot_prop[PROP_VALUE_MAX] = {0};
    
    while (true) {
        __system_property_get("sys.boot_completed", boot_prop);
        if (string(boot_prop) == "1") break;
        
        if (elapsed >= max_wait_sec) return false;
        sleep(3);
        elapsed += 3;
    }
    sleep(3);
    return true;
}

void daemonize() {
    pid_t pid = fork();
    if (pid < 0) exit(EXIT_FAILURE);
    if (pid > 0) exit(EXIT_SUCCESS); 
    if (setsid() < 0) exit(EXIT_FAILURE); 
    
    pid = fork();
    if (pid < 0) exit(EXIT_FAILURE);
    if (pid > 0) exit(EXIT_SUCCESS); 
    
    umask(0);
    chdir("/");
    
    DIR* fd_dir = opendir("/proc/self/fd");
    if (fd_dir) {
        int dir_fd = dirfd(fd_dir);
        struct dirent* entry;
        while ((entry = readdir(fd_dir)) != nullptr) {
            int fd = atoi(entry->d_name);
            if (fd > 2 && fd != dir_fd) close(fd);
        }
        closedir(fd_dir);
    } else {
        struct rlimit rl;
        getrlimit(RLIMIT_NOFILE, &rl);
        for (int fd = 3; fd < (int)rl.rlim_cur; ++fd) close(fd);
    }
    
    int dev_null = open("/dev/null", O_RDWR);
    if (dev_null != -1) {
        dup2(dev_null, STDIN_FILENO);   
        dup2(dev_null, STDOUT_FILENO);  
        dup2(dev_null, STDERR_FILENO);  
        if (dev_null > 2) close(dev_null);
    }
}

int main() {
    if (getuid() != 0) return 1;
    daemonize();

    EnvState env = load_env(CONST_ENV_STATE);
    
    hide_static_paths();
    
    if (!wait_for_boot()) {
        return 1; 
    }
    
    hide_dynamic_paths();
    apply_system_tweaks(env);

    return 0;
}
