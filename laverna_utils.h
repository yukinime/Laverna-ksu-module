#ifndef LAVERNA_UTILS_H
#define LAVERNA_UTILS_H

#include <cstdlib>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <memory>
#include <array>
#include <regex>
#include <vector>
#include <string.h> 
#include <random>
#include <algorithm>
#include <functional>

using namespace std;

inline const string CONST_MOD_DIR = "/data/adb/modules/laverna";
inline const string CONST_ENV_STATE = CONST_MOD_DIR + "/.env_state";
inline const string SUSFS_BIN = "/data/adb/ksu/bin/ksu_susfs";

inline bool safe_execute(const char* path, char* const args[]) {
    pid_t pid = fork();
    
    if (pid < 0) {
        return false; 
    }
    
    if (pid == 0) {
        execv(path, args);
        _exit(EXIT_FAILURE);
    } else {
        int status;
        waitpid(pid, &status, 0);
        return WIFEXITED(status) && WEXITSTATUS(status) == 0;
    }
}

inline bool safe_execute(const string& path, const vector<string>& args) {
    pid_t pid = fork();
    
    if (pid < 0) {
        return false; 
    }
    
    if (pid == 0) {
        vector<char*> c_args;
        c_args.reserve(args.size() + 1);
        for (const auto& arg : args) {
            c_args.push_back(strdup(arg.c_str())); 
        }
        c_args.push_back(nullptr);
        
        execv(path.c_str(), c_args.data());
        
        for (char* p : c_args) if (p) free(p);
        _exit(EXIT_FAILURE);
    } else {
        int status;
        waitpid(pid, &status, 0);
        return WIFEXITED(status) && WEXITSTATUS(status) == 0;
    }
}

inline bool safe_execute_cmd(const string& cmd) {
    pid_t pid = fork();
    if (pid < 0) return false;
    
    if (pid == 0) {
        execl("/system/bin/sh", "sh", "-c", cmd.c_str(), nullptr);
        _exit(EXIT_FAILURE);
    } else {
        int status;
        waitpid(pid, &status, 0);
        return WIFEXITED(status) && WEXITSTATUS(status) == 0;
    }
}

inline bool safe_execute_sh(const string& script_path) {
    char* args[] = {(char*)"sh", (char*)script_path.c_str(), nullptr};
    return safe_execute("/system/bin/sh", args);
}

struct EnvState {
    string new_hostname, rnd_tz, vbmeta_hash;
    int    vbmeta_size;
    string rnd_reason, setup_millis, d_marketname, d_product, locale; 
};

inline void trim_string(string& s) {
    size_t end = s.find_last_not_of(" \n\r\t");
    if (end != string::npos) {
        s.erase(end + 1);
    } else {
        s.clear();
        return;
    }
    
    size_t start = s.find_first_not_of(" \n\r\t");
    if (start != string::npos) {
        s.erase(0, start);
    }
}

inline EnvState load_env(const string& env_path) {
    EnvState env;
    env.vbmeta_size = 5504;
    
    ifstream file(env_path);
    if (!file.is_open()) return env;
    
    string line;
    map<string, string> m;
    regex pattern(R"(^([^=]+)=(.*)$)");
    smatch matches;

    while (getline(file, line)) {
        if (regex_match(line, matches, pattern)) {
            string key = matches[1].str();
            string val = matches[2].str();
            trim_string(val);
            m[key] = val;
        }
    }
    
    auto get_safe_val = [&](const string& key, const string& fallback) {
        return (m.count(key) && !m[key].empty()) ? m[key] : fallback;
    };

    env.new_hostname  = get_safe_val("NEW_HOSTNAME", "android-fallback");
    env.rnd_tz        = get_safe_val("RND_TZ", "Asia/Jakarta");
    env.vbmeta_hash   = get_safe_val("VBMETA_HASH", "0000000000000000000000000000000000000000");
    env.rnd_reason    = get_safe_val("RND_REASON", "reboot");
    env.setup_millis  = get_safe_val("SETUP_MILLIS", "1700000000000");
    env.d_marketname  = get_safe_val("D_MARKETNAME", "Xiaomi Device");
    env.d_product     = get_safe_val("D_PRODUCT", "dipper");
    env.locale        = get_safe_val("LOCALE", "id-ID");     

    try {
        if (m.count("VBMETA_SIZE") && !m["VBMETA_SIZE"].empty())
            env.vbmeta_size = stoi(m["VBMETA_SIZE"]);
    } catch (...) {
        env.vbmeta_size = 5504;
    }

    return env;
}

inline string exec_cmd(const string& cmd) {
    array<char, 128> buffer;
    string result;
    unique_ptr<FILE, decltype(&pclose)> pipe(popen(cmd.c_str(), "r"), pclose);
    if (!pipe) return "";
    while (fgets(buffer.data(), buffer.size(), pipe.get()) != nullptr) {
        result += buffer.data();
    }
    return result;
}

inline string get_resetprop_bin() {
    if (access("/data/adb/ksu/bin/resetprop", X_OK) == 0) return "/data/adb/ksu/bin/resetprop";
    if (access("/data/adb/ap/bin/resetprop", X_OK) == 0) return "/data/adb/ap/bin/resetprop";
    if (access("/data/adb/magisk/resetprop", X_OK) == 0) return "/data/adb/magisk/resetprop";
    return "resetprop"; 
}

inline mt19937& get_rng() {
    static mt19937 gen = []() {
        random_device rd;
        array<uint32_t, 8> seed_data;
        generate(seed_data.begin(), seed_data.end(), ref(rd));
        seed_seq seq(seed_data.begin(), seed_data.end());
        return mt19937(seq);
    }();
    return gen;
}

inline string gen_random_hex(int length) {
    const char hex_chars[] = "0123456789abcdef";
    string result;
    result.reserve(length);
    
    uniform_int_distribution<> dis(0, 15);
    
    for (int i = 0; i < length; ++i) {
        result += hex_chars[dis(get_rng())];
    }
    return result;
}

inline int gen_random_int(int min, int max) {
    uniform_int_distribution<> dis(min, max);
    return dis(get_rng());
}

#endif
