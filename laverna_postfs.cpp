#include <iostream>
#include <fstream>
#include <vector>
#include <sys/wait.h>
#include <unistd.h>
#include <regex>
#include <sstream>
#include "laverna_utils.h"

using namespace std;

const string MNT_SYMB = "/mnt/vendor/laverna_susfs";
const string ROM_PATTERN_PIPE = "arrow|awaken|cherish|corvus|crdroid|derp|evolution|lineage|miuimod|nusantara|pixel|superior|syberia";

const vector<string> CONST_DIRTY_PROPS = {
    "ro.boot.qemu", "ro.kernel.qemu", "ro.ksu.status", "ro.ksu.version",
    "ro.magisk.disable", "ro.magisk.hide", "ro.modversion", "ro.zygote.disable_gl_preload"
};

void inject_kernel_cmdline(const EnvState& env) {
    if (access(SUSFS_BIN.c_str(), X_OK) != 0) return;
    
    if (mkdir(MNT_SYMB.c_str(), 0755) != 0) {
        if (access(MNT_SYMB.c_str(), F_OK) != 0) {
            return; 
        }
    }
    
    string cmdline_file = MNT_SYMB + "/cmdline";
    string target_src = "/proc/cmdline";
    
    ifstream cmd_in(target_src);
    string content;
    
    if (cmd_in.is_open()) {
        content.assign((istreambuf_iterator<char>(cmd_in)), istreambuf_iterator<char>());
        cmd_in.close();
    }
    
    if (content.find("androidboot.verifiedbootstate") == string::npos) {
        if (access("/proc/bootconfig", F_OK) == 0) {
            target_src = "/proc/bootconfig";
            ifstream bc_in(target_src);
            if (bc_in.is_open()) {
                content.assign((istreambuf_iterator<char>(bc_in)), istreambuf_iterator<char>());
                bc_in.close();
            }
        }
    }
    
    content = regex_replace(content, regex("androidboot\\.verifiedbootstate=[^ \\n]*"), "androidboot.verifiedbootstate=green");
    
    if (content.find("androidboot.hwname=") != string::npos) {
        content = regex_replace(content, regex("androidboot\\.hwname=[^ \\n]*"), "androidboot.hwname=" + env.d_product);
    } else {
        if (!content.empty() && content.back() != '\n' && content.back() != ' ') content += " ";
        content += "androidboot.hwname=" + env.d_product;
    }
    
    if (content.find("androidboot.product.hardware.sku=") != string::npos) {
        content = regex_replace(content, regex("androidboot\\.product\\.hardware\\.sku=[^ \\n]*"), "androidboot.product.hardware.sku=" + env.d_product);
    } else {
        if (!content.empty() && content.back() != '\n' && content.back() != ' ') content += " ";
        content += "androidboot.product.hardware.sku=" + env.d_product;
    }

    if (!content.empty() && content.back() != '\n') content += "\n";
    
    ofstream cmd_out(cmdline_file);
    if (cmd_out.is_open()) {
        cmd_out << content;
        cmd_out.close();
    }
    
    string cmd = SUSFS_BIN + " set_cmdline_or_bootconfig " + cmdline_file;
    safe_execute_cmd(cmd);
}

void sterilize_properties_optimized() {
    string rp_bin = get_resetprop_bin();
    
    for (const auto& dp : CONST_DIRTY_PROPS) {
        safe_execute_cmd(rp_bin + " --delete \"" + dp + "\"");
    }

    istringstream prop_stream(exec_cmd(rp_bin + " | grep -iE '" + ROM_PATTERN_PIPE + "'"));
    string prop_line;
    while (getline(prop_stream, prop_line)) {
        size_t start = prop_line.find('[');
        size_t end = prop_line.find(']');
        if (start != string::npos && end != string::npos) {
            string prop_name = prop_line.substr(start + 1, end - start - 1);
            safe_execute_cmd(rp_bin + " --delete \"" + prop_name + "\"");
        }
    }

    vector<string> br_normal = {"ro.boot.bootreason", "ro.bootreason", "sys.boot.reason"};
    for (const auto& br : br_normal) safe_execute_cmd(rp_bin + " --delete \"" + br + "\"");
    
    vector<string> br_persist = {"persist.sys.boot.reason", "persist.sys.boot.reason.history", "sys.boot.reason.last"};
    for (const auto& p_br : br_persist) safe_execute_cmd(rp_bin + " -p --delete \"" + p_br + "\"");
}

void sterilize_vendor_configs() {
    if (access(SUSFS_BIN.c_str(), X_OK) != 0) return;
    
    if (access(MNT_SYMB.c_str(), F_OK) != 0) return;
    
    vector<string> target_files = {
        "/vendor/etc/selinux/vendor_sepolicy.cil", 
        "/system/etc/vintf/compatibility_matrix.device.xml", 
        "/vendor/etc/selinux/vendor_file_contexts"
    };
    
    for (const auto& tf : target_files) {
        if (access(tf.c_str(), F_OK) == 0) {
            string clean_file = "/mnt/vendor/laverna_susfs/" + tf.substr(tf.find_last_of('/') + 1);
            string cmd = "if grep -iqE '" + ROM_PATTERN_PIPE + "' '" + tf + "'; then "
                         "grep -ivE '" + ROM_PATTERN_PIPE + "' '" + tf + "' > '" + clean_file + "' && " +
                         SUSFS_BIN + " add_sus_kstat '" + tf + "' && " +
                         "chown $(stat -c '%u:%g' '" + tf + "') '" + clean_file + "' && " +
                         "chmod $(stat -c '%a' '" + tf + "') '" + clean_file + "' && " +
                         "chcon --reference='" + tf + "' '" + clean_file + "' && " +
                         "mount --bind '" + clean_file + "' '" + tf + "' && " +
                         SUSFS_BIN + " update_sus_kstat '" + tf + "' && " +
                         SUSFS_BIN + " add_sus_mount '" + tf + "'; fi";
            safe_execute_cmd(cmd);
        }
    }
}

void init_susfs_core() {
    if (access(SUSFS_BIN.c_str(), X_OK) != 0) return;
    
    vector<string> cmds = {
        "hide_sus_mnts_for_all_procs 1", "umount_for_zygote_system_process 1", "umount_for_zygote_iso_service 1", "enable_avc_log_spoofing 1",
        "add_sus_path " + CONST_MOD_DIR, "add_sus_path /sys/fs/cgroup/uid_0", "add_sus_path /sys/fs/cgroup/memory/uid_0",
        "add_try_umount /system/bin/su 1", "add_try_umount /system/xbin/su 1", "add_sus_path /system/bin/su", "add_sus_path /system/xbin/su",
        "add_try_umount /system/apex/com.android.art/bin/dex2oat 1", "add_try_umount /system/apex/com.android.art/bin/dex2oat64 1",
        "add_sus_path /sys/kernel/debug", "add_sus_path /sys/kernel/tracing"
    };
    for (const auto& c : cmds) safe_execute_cmd(SUSFS_BIN + " " + c);
}

void inject_identity(const EnvState& env) {
    string prop_file_path = "/dev/.identity.prop";
    ofstream prop_file(prop_file_path);
    
    if (prop_file.is_open()) {
        prop_file << "net.hostname=" << env.new_hostname << "\n"
                  << "persist.sys.timezone=" << env.rnd_tz << "\n"
                  << "persist.sys.locale=" << env.locale << "\n" 
                  << "ro.boot.vbmeta.digest=" << env.vbmeta_hash << "\n"
                  << "ro.boot.vbmeta.device_state=locked\n"
                  << "ro.boot.vbmeta.avb_version=1.2\n"
                  << "ro.boot.vbmeta.hash_alg=sha256\n"
                  << "ro.boot.vbmeta.size=" << env.vbmeta_size << "\n"
                  << "ro.boot.verifiedbootstate=green\n"
                  << "ro.boot.hwstate=NORMAL\n"
                  << "ro.boot.flash.locked=1\n"
                  << "ro.boot.veritymode=enforcing\n"
                  << "ro.boot.warranty_bit=0\n"
                  << "ro.warranty_bit=0\n"
                  << "ro.boot.secure_boot=1\n"
                  << "ro.debuggable=0\n"
                  << "ro.secure=1\n"
                  << "ro.adb.secure=1\n"
                  << "ro.is_ro_secure=1\n"
                  << "ro.build.type=user\n"
                  << "ro.build.tags=release-keys\n"
                  << "ro.build.keys=release-keys\n"
                  << "sys.oem_unlock_allowed=0\n"
                  << "ro.oem_unlock_supported=0\n"
                  << "ro.bootreason=" << env.rnd_reason << "\n"
                  << "sys.boot.reason=" << env.rnd_reason << "\n"
                  << "persist.sys.boot.reason=" << env.rnd_reason << "\n"
                  << "ro.com.google.setupwizard.setup_day_time=" << env.setup_millis << "\n";
        prop_file.close();
        
        string rp_bin = get_resetprop_bin();
        
        safe_execute_cmd(rp_bin + " --load \"" + prop_file_path + "\"");
        
        unlink(prop_file_path.c_str());
    }
}

int main() {
    if (getuid() != 0) return 1;

    EnvState env = load_env(CONST_ENV_STATE);
    
    inject_kernel_cmdline(env);        
    sterilize_vendor_configs();
    init_susfs_core();
    sterilize_properties_optimized();
    inject_identity(env);

    return 0;
}
