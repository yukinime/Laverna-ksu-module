#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <random>
#include <chrono>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#include <ctime>
#include <csignal>
#include <fcntl.h>
#include <cstdlib>
#include <cstring>
#include <glob.h>
#include <filesystem>
#include <dirent.h>
#include "laverna_prop.h"
#include "laverna_utils.h"

using namespace std;
namespace fs = std::filesystem;

int g_debug_mode = 0;
int g_reboot_mode = 1;

const string CONST_DECK_FILE = CONST_MOD_DIR + "/xiaomi_deck.txt";
const string CONST_DEBUG_LOG = "/sdcard/debug.txt";
const string CONST_PIF_DIR = "/data/adb/modules/playintegrityfix";
const string CONST_TRICKY_STORE_DIR = "/data/adb/tricky_store";
const string CONST_TRICKY_TARGET_FILE = CONST_TRICKY_STORE_DIR + "/target.txt";
const string CONST_TRICKY_PATCH_FILE = CONST_TRICKY_STORE_DIR + "/security_patch.txt";

const string CONST_C_CYAN   = "\033[1;36m";
const string CONST_C_GREEN  = "\033[1;32m";
const string CONST_C_YELLOW = "\033[1;33m";
const string CONST_C_RESET  = "\033[0m";
const string CONST_CLEAR_SCR = "\033[2J\033[1;1H";

struct LavernaState {
    string d_manufacturer, d_marketname, d_sku, d_brand, d_product, d_board, d_platform, d_devcode;
    string d_tac;
    int d_year;
    int api_lvl;
    string real_release, os_letter;
    string rnd_tz, new_security_patch, new_date, setup_millis;
    long long epoch;
    int miui_v;
    string new_id, new_incremental, new_fingerprint, new_description;
    string new_serial, new_hostname, new_host, spoofed_flavor, rnd_reason, vbmeta_hash;
    int vbmeta_size;
    bool is_mtk;
};

int ui_fd = STDOUT_FILENO;

void release_wakelock(int signum) {
    ofstream wl("/sys/power/wake_unlock");
    if (wl.is_open()) { wl << "sys_update_lock\n"; wl.close(); }
    exit(signum);
}

void write_wakelock() {
    ofstream wl("/sys/power/wake_lock");
    if (wl.is_open()) { wl << "sys_update_lock\n"; wl.close(); }
}

void setup_io() {
    ui_fd = dup(STDOUT_FILENO);
    if (g_debug_mode == 0) {
        int null_fd = open("/dev/null", O_WRONLY);
        if (null_fd != -1) {
            dup2(null_fd, STDOUT_FILENO);
            dup2(null_fd, STDERR_FILENO);
            close(null_fd);
        }
    } else {
        int log_fd = open(CONST_DEBUG_LOG.c_str(), O_WRONLY | O_CREAT | O_TRUNC, 0666);
        if (log_fd != -1) {
            dup2(log_fd, STDOUT_FILENO);
            dup2(log_fd, STDERR_FILENO);
            close(log_fd);
        }
    }
}

void print_ui(const string& msg) { dprintf(ui_fd, "%s", msg.c_str()); }
void run_ui_new(const string& task) { 
    dprintf(ui_fd, "   [%s+%s] %-40s ", CONST_C_GREEN.c_str(), CONST_C_RESET.c_str(), task.c_str()); 
}
void ok_ui_new() { dprintf(ui_fd, "done\n"); }

string to_lower(string s) { transform(s.begin(), s.end(), s.begin(), ::tolower); return s; }
string to_upper(string s) { transform(s.begin(), s.end(), s.begin(), ::toupper); return s; }

void mkdir_p(const string& path) { fs::create_directories(path); }

void kill_process_by_name(const string& target_name) {
    DIR* dir = opendir("/proc");
    if (!dir) return;

    struct dirent* entry;
    while ((entry = readdir(dir)) != nullptr) {
        int pid = atoi(entry->d_name);
        if (pid > 0) {
            string cmdline_path = "/proc/" + to_string(pid) + "/cmdline";
            ifstream cmdline_file(cmdline_path);
            
            if (cmdline_file.is_open()) {
                string process_name;
                if (getline(cmdline_file, process_name, '\0')) {
                    if (process_name == target_name || process_name.find(target_name + ":") == 0) {
                        kill(pid, SIGKILL);
                    }
                }
            }
        }
    }
    closedir(dir);
}

// Fase 1: Parse Database
void run_phase1_parse_db(LavernaState& state) {
    run_ui_new("parsing master database");
    vector<int> deck;
    ifstream deck_in(CONST_DECK_FILE);
    string line;
    while (getline(deck_in, line)) {
        if (line.empty()) continue;
        try {
            int idx = stoi(line);
            if (idx >= 0 && (size_t)idx < DATABASE_SIZE)
                deck.push_back(idx);
        } catch (...) { }
    }
    deck_in.close();

    if (deck.empty()) {
        for (size_t i = 0; i < DATABASE_SIZE; ++i) deck.push_back(i);
        
        random_device rd;
        mt19937 g(rd());
        shuffle(deck.begin(), deck.end(), g);
    }

    int chosen_index = deck.front();
    deck.erase(deck.begin());
    ofstream deck_out(CONST_DECK_FILE);
    for (int idx : deck) deck_out << idx << "\n";
    deck_out.close();

    DeviceEntry d = device_database[chosen_index];
    state.d_manufacturer = d.manufacturer;
    state.d_marketname = d.marketname;
    state.d_sku = d.sku;
    state.d_brand = d.brand;
    state.d_product = d.product;
    state.d_board = d.device;
    state.d_platform = d.platform;
    state.d_devcode = d.devcode;
    state.d_year = d.release_year;
    state.d_tac = d.tac;

    ok_ui_new();
}

// Fase 2: Smart Logic
void run_phase2_smart_logic(LavernaState& state) {
    run_ui_new("calculating temporal logic");
    
    int full_year_int = state.d_year + gen_random_int(0, 1);
    string full_year = to_string(full_year_int);
    string yy_str = full_year.substr(2, 2); 
    
    if      (full_year_int <= 2017) state.api_lvl = 24; 
    else if (full_year_int == 2018) state.api_lvl = 27; 
    else if (full_year_int == 2019) state.api_lvl = 28; 
    else                            state.api_lvl = 29; 

    state.real_release = "10";
    state.os_letter    = "Q";
    state.rnd_tz = CONST_TZ_LIST[gen_random_int(0, CONST_TZ_LIST.size() - 1)];
    
    int rnd_mm_num = gen_random_int(1, 12);
    char rnd_mm[3]; snprintf(rnd_mm, sizeof(rnd_mm), "%02d", rnd_mm_num);

    int max_days;
    if (rnd_mm_num == 2) max_days = (full_year_int % 4 == 0 && (full_year_int % 100 != 0 || full_year_int % 400 == 0)) ? 29 : 28;
    else if (rnd_mm_num == 4 || rnd_mm_num == 6 || rnd_mm_num == 9 || rnd_mm_num == 11) max_days = 30;
    else max_days = 31;

    int rnd_dd_num = gen_random_int(1, max_days);
    char rnd_dd[3]; snprintf(rnd_dd, sizeof(rnd_dd), "%02d", rnd_dd_num);

    string sec_day = (gen_random_int(0, 1) == 0) ? "01" : "05";
    state.new_security_patch = full_year + "-" + string(rnd_mm) + "-" + sec_day;

    ifstream tricky_in(CONST_TRICKY_PATCH_FILE);
    if (tricky_in.is_open()) {
        string t_line;
        while (getline(tricky_in, t_line)) {
            if (t_line.find("boot=") == 0) {
                state.new_security_patch = t_line.substr(5);
                state.new_security_patch.erase(remove(state.new_security_patch.begin(), state.new_security_patch.end(), '\r'), state.new_security_patch.end());
                state.new_security_patch.erase(remove(state.new_security_patch.begin(), state.new_security_patch.end(), '\n'), state.new_security_patch.end());
                break;
            }
        }
    }

    struct tm t = {};
    t.tm_year = full_year_int - 1900;
    t.tm_mon = rnd_mm_num - 1;
    t.tm_mday = rnd_dd_num;
    t.tm_hour = gen_random_int(0, 23);
    t.tm_min = gen_random_int(0, 59);
    t.tm_sec = gen_random_int(0, 59);
    
    setenv("TZ", "Asia/Shanghai", 1);
    tzset();
    
    state.epoch = mktime(&t);
    
    char date_buf[100];
    
    time_t t_epoch = static_cast<time_t>(state.epoch);
    strftime(date_buf, sizeof(date_buf), "%a %b %d %H:%M:%S %Z %Y", localtime(&t_epoch));
    state.new_date = date_buf;
    
    setenv("TZ", state.rnd_tz.c_str(), 1); 
    tzset();

    long long setup_epoch = time(nullptr) - (86400 + gen_random_int(0, 518400));
    state.setup_millis = to_string(setup_epoch) + "000";

    state.is_mtk = (state.d_platform.find("mt") == 0 || state.d_platform.find("helio") == 0);
    string prefix_q = (!state.is_mtk) ? "KQ1" : "P1A";
    
    string id_suffix = ".00" + to_string(gen_random_int(1, 9));
    state.new_id = state.os_letter + prefix_q + "." + yy_str + string(rnd_mm) + string(rnd_dd) + id_suffix;

    int miui_major = 0;
    int miui_choice = gen_random_int(0, 1);

    if (full_year_int <= 2017) { state.miui_v = 9; miui_major = gen_random_int(0, 3); } 
    else if (full_year_int == 2018) { state.miui_v = 10; miui_major = gen_random_int(0, 3); } 
    else if (full_year_int == 2019) { state.miui_v = (miui_choice == 0) ? 10 : 11; miui_major = gen_random_int(1, 3); }
    else if (full_year_int == 2020) { state.miui_v = (miui_choice == 0) ? 11 : 12; miui_major = (state.miui_v == 11) ? gen_random_int(1, 3) : gen_random_int(0, 2); }
    else if (full_year_int == 2021) { state.miui_v = 12; miui_major = (miui_choice == 0) ? 0 : 5; } 
    else { state.miui_v = (miui_choice == 0) ? 12 : 13; miui_major = (state.miui_v == 12) ? 5 : 0; }

    state.new_incremental = "V" + to_string(state.miui_v) + "." + to_string(miui_major) + "." + to_string(gen_random_int(1, 9)) + ".0." + state.os_letter + state.d_devcode + "MIXM";
    state.new_fingerprint = state.d_brand + "/" + state.d_product + "/" + state.d_board + ":" + state.real_release + "/" + state.new_id + "/" + state.new_incremental + ":user/release-keys";
    state.new_description = state.d_product + "-user " + state.real_release + " " + state.new_id + " " + state.new_incremental + " release-keys";

    int sn_length = (state.d_year <= 2018) ? 8 : (state.d_year <= 2020 ? 12 : 16);
    
    auto gen_random_alphanum = [](int length) {
        const char charset[] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";
        string result;
        result.reserve(length);
        for (int i = 0; i < length; ++i) {
            result += charset[gen_random_int(0, sizeof(charset) - 2)];
        }
        return result;
    };
    
    state.new_serial = gen_random_alphanum(sn_length);

    string b_lower = to_lower(state.d_brand);
    int hn_prob = gen_random_int(0, 2);
    if (b_lower == "xiaomi" || b_lower == "redmi" || b_lower == "poco") {
        state.new_hostname = (hn_prob == 0) ? b_lower + "-" + gen_random_hex(6) : (hn_prob == 1 ? state.d_board : "android-" + gen_random_hex(16));
    } else {
        state.new_hostname = "android-" + gen_random_hex(16);
    }

    state.new_host = CONST_HOST_NAMES[gen_random_int(0, CONST_HOST_NAMES.size() - 1)] + "-" + to_string(gen_random_int(10, 99)) + ".bj";
    state.spoofed_flavor = b_lower + "_" + state.d_board + "-user";
    state.rnd_reason = CONST_BOOT_REASONS[gen_random_int(0, CONST_BOOT_REASONS.size() - 1)];
    
    state.vbmeta_hash = gen_random_hex(64);
    state.vbmeta_size = 5504 + (gen_random_int(1, 11) * 1024);
    
    ok_ui_new();
}

// Fase 3: Inject Props
void run_phase3_inject_props(const LavernaState& s) {
    run_ui_new("injecting susfs engine");
    
    string sys_prop_tmp = CONST_MOD_DIR + "/system.prop.tmp";
    string sys_prop_final = CONST_MOD_DIR + "/system.prop";
    
ofstream sys_prop(sys_prop_tmp);
    if (sys_prop.is_open()) {
        vector<string> parts = {"", "system.", "vendor.", "product.", "odm.", "system_ext."};
        for (const string& p : parts) {
            sys_prop << "ro.product." << p << "brand=" << s.d_brand << "\n"
                     << "ro.product." << p << "name=" << s.d_product << "\n"
                     << "ro.product." << p << "device=" << s.d_board << "\n"
                     << "ro.product." << p << "model=" << s.d_sku << "\n"
                     << "ro.product." << p << "marketname=" << s.d_marketname << "\n"
                     << "ro.product." << p << "manufacturer=" << s.d_manufacturer << "\n"
                     << "ro." << p << "build.product=" << s.d_product << "\n" 
                     << "ro." << p << "build.fingerprint=" << s.new_fingerprint << "\n"
                     << "ro." << p << "build.version.release=" << s.real_release << "\n"
                     << "ro." << p << "build.date=" << s.new_date << "\n"
                     << "ro." << p << "build.date.utc=" << s.epoch << "\n"
                     << "ro." << p << "build.id=" << s.new_id << "\n"
                     << "ro." << p << "build.version.incremental=" << s.new_incremental << "\n"
                     << "ro." << p << "build.version.security_patch=" << s.new_security_patch << "\n";
        }
        sys_prop << "ro.build.flavor=" << s.spoofed_flavor << "\n"
                 << "ro.product.first_api_level=" << s.api_lvl << "\n"
                 << "ro.board.first_api_level=" << s.api_lvl << "\n"
                 << "ro.serialno=" << s.new_serial << "\n"
                 << "ro.boot.serialno=" << s.new_serial << "\n"
                 << "ro.bootloader=" << s.d_board << "\n"
                 << "ro.board.platform=" << s.d_platform << "\n" 
                 << "ro.hardware=" << s.d_board << "\n"
                 << "ro.soc.manufacturer=" << (s.is_mtk ? "Mediatek" : "Qualcomm") << "\n"
                 << "ro.soc.model=" << s.d_platform << "\n"
                 << "ro.com.google.clientidbase=android-xiaomi\n"
                 << "ro.com.google.clientidbase.ms=android-xiaomi\n"
                 << "ro.bootimage.build.fingerprint=" << s.new_fingerprint << "\n"
                 << "ro.boot.product.hardware.sku=" << s.d_sku << "\n"
                 << "ro.product.system_dlkm.marketname=" << s.d_marketname << "\n"
                 << "ro.product.vendor_dlkm.marketname=" << s.d_marketname << "\n"
                 << "ro.vendor.build.security_patch=" << s.new_security_patch << "\n"
                 << "ro.build.description=" << s.new_description << "\n"
                 << "ro.build.display.id=" << s.new_incremental << "\n"
                 << "ro.build.user=builder\n"
                 << "ro.build.host=" << s.new_host << "\n"
                 << "ro.product.mod_device=" << s.d_board << "_global\n"
                 << "ro.boot.hwc=Global\n"
                 << "ro.boot.hwcountry=ID\n"
                 << "ro.product.locale=id-ID\n"
                 << "ro.miui.ui.version.code=" << s.miui_v << "\n"
                 << "ro.miui.ui.version.name=V" << s.miui_v << "\n"
                 << "ro.miui.version.code_time=" << s.epoch << "\n"
                 << "ro.miui.customized_clientid=2\n"
                 << "ro.miui.region=ID\n"
                 << "ro.miui.build.region=global\n";
        sys_prop.close();
        
        rename(sys_prop_tmp.c_str(), sys_prop_final.c_str());
    }    

    string pif_prop_tmp = CONST_PIF_DIR + "/custom.pif.prop.tmp";
    string pif_prop_final = CONST_PIF_DIR + "/custom.pif.prop";
    ofstream pif_prop(pif_prop_tmp);
    if (pif_prop.is_open()) {
        pif_prop << "MANUFACTURER=" << s.d_manufacturer << "\n"
                 << "MODEL=" << s.d_sku << "\n"
                 << "FINGERPRINT=" << s.new_fingerprint << "\n"
                 << "BRAND=" << s.d_brand << "\n"
                 << "PRODUCT=" << s.d_product << "\n"
                 << "DEVICE=" << s.d_board << "\n"
                 << "RELEASE=" << s.real_release << "\n"
                 << "ID=" << s.new_id << "\n"
                 << "INCREMENTAL=" << s.new_incremental << "\n"
                 << "TYPE=user\nTAGS=release-keys\n"
                 << "SECURITY_PATCH=" << s.new_security_patch << "\n"
                 << "DEVICE_INITIAL_SDK_INT=" << s.api_lvl << "\n"
                 << "*.build.id=" << s.new_id << "\n"
                 << "*.security_patch=" << s.new_security_patch << "\n"
                 << "*api_level=" << s.api_lvl << "\n"
                 << "spoofBuild=1\nspoofProps=1\nspoofProvider=0\nspoofSignature=0\nspoofVendingFinger=1\nspoofVendingSdk=1\nverboseLogs=0\n";
        pif_prop.close();
        rename(pif_prop_tmp.c_str(), pif_prop_final.c_str());
    }

    string tricky_target_tmp = CONST_TRICKY_TARGET_FILE + ".tmp";
    ofstream tricky_target(tricky_target_tmp);
    if (tricky_target.is_open()) {
        for (const auto& pkg : CONST_TRICKY_TARGETS) tricky_target << pkg << "\n";
        tricky_target.close();
        rename(tricky_target_tmp.c_str(), CONST_TRICKY_TARGET_FILE.c_str());
    }
    
    string env_state_tmp = CONST_ENV_STATE + ".tmp";
    ofstream env_state(env_state_tmp);
    if (env_state.is_open()) {
        env_state << "NEW_HOSTNAME=" << s.new_hostname << "\n"
                  << "RND_TZ=" << s.rnd_tz << "\n"
                  << "VBMETA_HASH=" << s.vbmeta_hash << "\n"
                  << "VBMETA_SIZE=" << s.vbmeta_size << "\n"
                  << "RND_REASON=" << s.rnd_reason << "\n"
                  << "D_MARKETNAME=" << s.d_marketname << "\n"
                  << "D_PRODUCT=" << s.d_product << "\n"
                  << "SETUP_MILLIS=" << s.setup_millis << "\n"
                  << "LOCALE=id-ID\n";
        env_state.close();
        rename(env_state_tmp.c_str(), CONST_ENV_STATE.c_str());
    }
    
    try {
        if (fs::exists(CONST_MOD_DIR + "/system.prop")) {
            fs::permissions(CONST_MOD_DIR + "/system.prop", fs::perms::owner_read | fs::perms::owner_write | fs::perms::group_read | fs::perms::others_read);
        }
        if (fs::exists(CONST_PIF_DIR + "/custom.pif.prop")) {
            fs::permissions(CONST_PIF_DIR + "/custom.pif.prop", fs::perms::owner_read | fs::perms::owner_write | fs::perms::group_read | fs::perms::others_read);
        }
        if (fs::exists(CONST_TRICKY_TARGET_FILE)) {
            fs::permissions(CONST_TRICKY_TARGET_FILE, fs::perms::owner_read | fs::perms::owner_write | fs::perms::group_read | fs::perms::others_read);
        }
    } catch (const fs::filesystem_error& e) {
    }

    safe_execute("/system/bin/chcon", {"/system/bin/chcon", "-R", "u:object_r:magisk_file:s0", CONST_MOD_DIR});

    ok_ui_new();
}

string gen_digits(int len) {
    string str = "";
    for (int i = 0; i < len; ++i) {
        str += to_string(gen_random_int(0, 9));
    }
    return str;
}

string generate_luhn(string prefix, int total_len) {
    int payload_len = total_len - 1;
    int rem_len = payload_len - prefix.length();
    string base = prefix + gen_digits(rem_len);
    
    int sum = 0;
    for (int i = 1; i <= payload_len; ++i) {
        int d = base[i - 1] - '0';
        int pos_from_right = payload_len - i + 1;
        
        if (pos_from_right % 2 == 1) {
            int v = d * 2;
            if (v > 9) v -= 9;
            sum += v;
        } else {
            sum += d;
        }
    }
    int check = (10 - (sum % 10)) % 10;
    return base + to_string(check);
}

// Fase 4: Network Sync
void run_phase4_network_sync(const LavernaState& s) {
    run_ui_new("syncing networking hook");

    if (access("/data/data/com.device.emulator.pro", F_OK) != 0) {
        ok_ui_new();
        return;
    }

    string rnd_imei1 = generate_luhn(s.d_tac, 15);
    string rnd_imei2 = generate_luhn(s.d_tac, 15);
    
    vector<pair<string, string>> operators = {
            {"IM3", "51001"}, {"IND INDOSAT", "51001"}, {"INDOSAT", "51001"}, 
            {"Indosat Ooredoo", "51001"}, {"INDOSATOOREDOO", "51001"},
            {"TELKOMSEL", "51010"}, {"IND TELKOMSEL", "51010"}, {"IND-TELKOMSEL", "51010"}, 
            {"TSEL", "51010"}, {"T-SEL", "51010"}, {"TELKOMSEL IND", "51010"},
            {"3", "51089"}, {"Three", "51089"}, {"Hutchison", "51089"}, {"HUTCHISON INDONESIA", "51089"},
            {"XL", "51011"}, {"IND XL", "51011"}, {"XL Axiata", "51011"}, 
            {"AXIS", "51011"}, {"XL 4G LTE", "51011"},
            {"Smartfren", "51009"}, {"smartfren", "51009"}
    };
    auto op = operators[gen_random_int(0, operators.size() - 1)];
    string op_name = op.first;
    string mnc = op.second;

    string rnd_iccid = generate_luhn("8962" + mnc, 19);
    string rnd_imsi = mnc + gen_digits(10);
    string rnd_phone = "628" + gen_digits(gen_random_int(8, 10));

    vector<string> mac_ouis = {"14:f6:5a", "38:a4:ed", "64:b4:73", "5c:40:71", "a4:c3:be", "fc:43:45", "00:9e:c8", "00:c3:0a", "04:b1:67", "04:c8:07", "08:1c:6e", "10:2a:b3", "18:01:f1", "04:10:6b", "0c:1d:af"};
    string rnd_oui = mac_ouis[gen_random_int(0, mac_ouis.size() - 1)];
    
    char buf_mac_w[64], buf_mac_b[64];
    int b4 = gen_random_int(0, 255), b5 = gen_random_int(0, 255), b6_w = gen_random_int(0, 255);
    int b6_b = gen_random_int(0, 255); 
    snprintf(buf_mac_w, sizeof(buf_mac_w), "%s:%02x:%02x:%02x", rnd_oui.c_str(), b4, b5, b6_w);
    snprintf(buf_mac_b, sizeof(buf_mac_b), "%s:%02x:%02x:%02x", rnd_oui.c_str(), b4, b5, b6_b);

    vector<string> s_pref = {"IndiHome", "Warkop", "Kost", "Keluarga", "Warung", "Cafe", "Rumah", "Toko", "Ayam_Geprek", "ZTE", "MyRepublic"};
    vector<string> s_suff = {"Berkah", "Putri", "Putra", "Budi", "Jaya", "Makmur", "Santuy", "Gratis", "5G", "2.4G", "Lantai_2", "Admin"};
    string rnd_ssid;
    int s_pat = gen_random_int(0, 2);
    if (s_pat == 0) rnd_ssid = s_pref[gen_random_int(0, s_pref.size() - 1)] + "_" + s_suff[gen_random_int(0, s_suff.size() - 1)];
    else if (s_pat == 1) rnd_ssid = s_pref[gen_random_int(0, s_pref.size() - 1)] + " " + s_suff[gen_random_int(0, s_suff.size() - 1)];
    else {
        char buf_ssid[64];
        snprintf(buf_ssid, sizeof(buf_ssid), "%s_%04X", s_pref[gen_random_int(0, s_pref.size() - 1)].c_str(), gen_random_int(0, 65535));
        rnd_ssid = buf_ssid;
    }

    string dep_dir = "/data/data/com.device.emulator.pro/shared_prefs";
    safe_execute_cmd("mkdir -p " + dep_dir);

    string pref_file = dep_dir + "/user_prefs.xml";

    string xml_content = "<?xml version='1.0' encoding='utf-8' standalone='yes' ?>\n"
                         "<map>\n"
                         "    <boolean name=\"mob\" value=\"true\" />\n"
                         "    <string name=\"mob_val\">" + rnd_phone + "</string>\n"
                         "    <boolean name=\"simcs\" value=\"true\" />\n"
                         "    <string name=\"simcs_val\">" + rnd_iccid + "</string>\n"
                         "    <boolean name=\"bmac\" value=\"true\" />\n"
                         "    <string name=\"bmac_val\">" + string(buf_mac_b) + "</string>\n"
                         "    <boolean name=\"wmac\" value=\"true\" />\n"
                         "    <string name=\"wmac_val\">" + string(buf_mac_w) + "</string>\n"
                         "    <boolean name=\"wssid\" value=\"true\" />\n"
                         "    <string name=\"wssid_val\">&quot;" + rnd_ssid + "&quot;</string>\n"
                         "    <boolean name=\"operator\" value=\"true\" />\n"
                         "    <string name=\"oitem_val\">" + op_name + "</string>\n"
                         "    <int name=\"oitem\" value=\"535\" />\n"
                         "    <boolean name=\"subid\" value=\"true\" />\n"
                         "    <string name=\"subid_val\">" + rnd_imsi + "</string>\n"
                         "    <boolean name=\"imei_behave\" value=\"true\" />\n"
                         "    <boolean name=\"imei\" value=\"true\" />\n"
                         "    <string name=\"imei_val1\">" + rnd_imei1 + "</string>\n"
                         "    <string name=\"imei_val2\">" + rnd_imei2 + "</string>\n"
                         "    <boolean name=\"imei_chk1\" value=\"true\" />\n"
                         "    <boolean name=\"imei_chk2\" value=\"true\" />\n"
                         "    <boolean name=\"country_lk\" value=\"true\" />\n"
                         "    <string name=\"citem_val\">Indonesia</string>\n"
                         "    <string name=\"ciso_val\">id</string>\n"
                         "    <int name=\"citem\" value=\"88\" />\n"
                         "    <string name=\"mitem_val\">" + mnc + "</string>\n"
                         "    <int name=\"mitem\" value=\"931\" />\n"
                         "    <boolean name=\"serial\" value=\"false\" />\n"
                         "    <boolean name=\"adsid\" value=\"false\" />\n"
                         "    <boolean name=\"email\" value=\"false\" />\n"
                         "    <boolean name=\"deviceid\" value=\"false\" />\n"
                         "    <boolean name=\"gsfid\" value=\"false\" />\n"
                         "</map>\n";

    ofstream xml_out(pref_file);
    if (xml_out.is_open()) {
        xml_out << xml_content;
        xml_out.close();
    }

    string get_uid_cmd = "stat -c '%U' /data/data/com.device.emulator.pro";
    string dep_uid = exec_cmd(get_uid_cmd);
    
    size_t end = dep_uid.find_last_not_of(" \n\r\t");
    if (end != string::npos) dep_uid.erase(end + 1);

    if (!dep_uid.empty() && dep_uid.find("u0_a") != string::npos) {
        safe_execute_cmd("chown " + dep_uid + ":" + dep_uid + " " + pref_file);
        safe_execute_cmd("chmod 0660 " + pref_file);
        safe_execute_cmd("restorecon -R /data/data/com.device.emulator.pro >/dev/null 2>&1");
    } else {
        safe_execute_cmd("chmod 0666 " + pref_file); 
    }
    
    ok_ui_new();
}

// Fase 5: Amnesia Wipe
void run_phase5_amnesia_wipe() {
    run_ui_new("applying system anesthesia");

    safe_execute_cmd("settings put global hide_error_dialogs 1");
    
    safe_execute("/system/bin/svc", {"/system/bin/svc", "wifi", "disable"});
    safe_execute("/system/bin/svc", {"/system/bin/svc", "data", "disable"});

    vector<string> initial_targets = {
        "com.google.android.gms", "com.google.android.gsf",
        "com.android.vending", "com.google.android.gms.unstable"
    };
    for (const auto& pkg : initial_targets) {
        safe_execute_cmd("am force-stop " + pkg);
        kill_process_by_name(pkg);
    }

    ok_ui_new();
    run_ui_new("dynamic hyper-amnesia wipe");

    vector<string> all_pkgs;
    all_pkgs.reserve(CONST_TARGET_PACKAGES.size() + CONST_DATA_ONLY_TARGETS.size());
    all_pkgs.insert(all_pkgs.end(), CONST_TARGET_PACKAGES.begin(), CONST_TARGET_PACKAGES.end());
    all_pkgs.insert(all_pkgs.end(), CONST_DATA_ONLY_TARGETS.begin(), CONST_DATA_ONLY_TARGETS.end());

    for (const auto& pkg : all_pkgs) {
        safe_execute_cmd("am force-stop " + pkg);
        kill_process_by_name(pkg);
    }

    auto surgical_wipe = [](const string& base_dir, const vector<string>& packages, bool is_exact_path) {
        if (!fs::exists(base_dir)) return;

        if (is_exact_path) {
            for (const auto& pkg : packages) {
                string exact_path = base_dir + "/" + pkg;
                if (fs::exists(exact_path)) {
                    error_code ec;
                    fs::remove_all(exact_path, ec);
                }
            }
        } else {
            try {
                for (const auto& entry : fs::directory_iterator(base_dir)) {
                    string folder_name = entry.path().filename().string();
                    for (const auto& pkg : packages) {
                        if (folder_name == pkg || folder_name.find(pkg + "-") == 0) {
                            error_code ec;
                            fs::remove_all(entry.path(), ec);
                            break;
                        }
                    }
                }
            } catch (...) {}
        }
    };

    surgical_wipe("/data/app", CONST_TARGET_PACKAGES, false);
    surgical_wipe("/data/dalvik-cache", all_pkgs, false);

    const vector<string> exact_base_dirs = {
        "/data/data", "/data/user_ce/0", "/data/user_de/0",
        "/data/misc/profiles/cur/0", "/data/misc/profiles/ref",
        "/storage/emulated/0/Android/data", "/storage/emulated/0/Android/media", "/storage/emulated/0/Android/obb"
    };
    for (const auto& base_dir : exact_base_dirs) {
        surgical_wipe(base_dir, all_pkgs, true);
    }

    vector<string> static_wipe_targets;
    static_wipe_targets.insert(static_wipe_targets.end(), CONST_WIPE_TRACKER_DATA.begin(), CONST_WIPE_TRACKER_DATA.end());
    static_wipe_targets.insert(static_wipe_targets.end(), CONST_WIPE_SYSTEM_DATA.begin(), CONST_WIPE_SYSTEM_DATA.end());
    static_wipe_targets.insert(static_wipe_targets.end(), CONST_WIPE_ACCOUNT_DATA.begin(), CONST_WIPE_ACCOUNT_DATA.end());

    for (const auto& target : static_wipe_targets) {
        glob_t glob_result;
        memset(&glob_result, 0, sizeof(glob_result));
        if (glob(target.c_str(), GLOB_NOSORT, NULL, &glob_result) == 0) {
            for (size_t j = 0; j < glob_result.gl_pathc; ++j) {
                std::error_code ec;
                fs::remove_all(glob_result.gl_pathv[j], ec);
            }
        }
        globfree(&glob_result);
    }

    safe_execute("/system/bin/ip", {"/system/bin/ip", "neigh", "flush", "all"});
    safe_execute("/system/bin/ip", {"/system/bin/ip", "route", "flush", "cache"});
    
    ok_ui_new();
}

// Fase 6: Finish and Reboot
void run_phase6_finish_and_reboot(const LavernaState& s) {
    ofstream dc("/proc/sys/vm/drop_caches");
    if (dc.is_open()) { dc << "3\n"; dc.close(); }
    
    safe_execute("/system/bin/logcat", {"/system/bin/logcat", "-b", "all", "-c"});
    safe_execute("/system/bin/dmesg", {"/system/bin/dmesg", "-C"});
    
    sync(); 

    print_ui("\n── spoofed fingerprint ───────────────────────────────\n\n");
    dprintf(ui_fd, "   :: %-12s : %s\n", "market", s.d_marketname.c_str());
    dprintf(ui_fd, "   :: %-12s : %s\n", "sku id", s.d_sku.c_str());
    dprintf(ui_fd, "   :: %-12s : %s\n", "board name", s.d_board.c_str());
    dprintf(ui_fd, "   :: %-12s : %s\n", "product", s.d_product.c_str());
    dprintf(ui_fd, "   :: %-12s : Android %s (MIUI %d)\n", "os release", s.real_release.c_str(), s.miui_v);
    dprintf(ui_fd, "   :: %-12s : %s\n", "build id", s.new_id.c_str());
    dprintf(ui_fd, "   :: %-12s : %s\n", "serial", s.new_serial.c_str());

    print_ui("\n── system state ──────────────────────────────────────\n\n");

    if (g_reboot_mode == 1) {
        dprintf(ui_fd, "   [%s!%s] initiating hyper-reboot...      \n", CONST_C_YELLOW.c_str(), CONST_C_RESET.c_str());
        
        sync(); 
        sleep(1);       
        
        safe_execute("/system/bin/setprop", {"/system/bin/setprop", "sys.powerctl", "reboot,userrequested"});
    } else {
        ofstream wl("/sys/power/wake_unlock");
        if (wl.is_open()) { wl << "sys_update_lock\n"; wl.close(); }
        dprintf(ui_fd, "   [%s!%s] auto-reboot disabled. manual reboot required.\n\n", CONST_C_YELLOW.c_str(), CONST_C_RESET.c_str());
    }
}

int main(int argc, char* argv[]) {
    for (int i = 1; i < argc; ++i) {
        string arg = argv[i];
        if (arg == "debug" || arg == "--debug" || arg == "-d") g_debug_mode = 1;
        if (arg == "--no-reboot" || arg == "-n") g_reboot_mode = 0;
    }

    mkdir_p(CONST_MOD_DIR);
    mkdir_p(CONST_PIF_DIR);
    mkdir_p(CONST_TRICKY_STORE_DIR);
    
    setup_io();
    
    signal(SIGINT, release_wakelock);
    signal(SIGTERM, release_wakelock);
    signal(SIGHUP, release_wakelock);
    write_wakelock();

    print_ui(CONST_CLEAR_SCR);
    
    print_ui(CONST_C_CYAN + R"(
    __                                   
   / /   ____ __   _____  _________  ____
  / /   / __ `| | / / _ \/ ___/ __ \/ __ `
 / /___/ /_/ /| |/ /  __/ /  / / / / /_/ / 
/_____/\__,_/ |___/\___/_/  /_/ /_/\__,_/  
                           [SPECTER CORE]
)" + CONST_C_RESET + "\n");

    print_ui("── boot sequence ─────────────────────────────────────\n\n");

    LavernaState state;
    
    run_phase1_parse_db(state);
    run_phase2_smart_logic(state);
    run_phase3_inject_props(state);
    run_phase4_network_sync(state);
    run_phase5_amnesia_wipe();
    run_phase6_finish_and_reboot(state);

    return 0;
}
