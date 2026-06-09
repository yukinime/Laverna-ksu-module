#ifndef LAVERNA_PROP_H
#define LAVERNA_PROP_H

#include <cstddef>
#include <vector>
#include <string>

using namespace std;

struct DeviceEntry {
    const char* manufacturer;
    const char* marketname;
    const char* sku;
    const char* brand;
    const char* product;
    const char* device;
    const char* platform;
    const char* devcode;
    int release_year;
    const char* tac;
};

inline const DeviceEntry device_database[] = {
    {"Xiaomi", "Mi 8", "M1803E1A", "Xiaomi", "dipper", "dipper", "sdm845", "EA", 2018, "86762503"},
    {"Xiaomi", "Mi 8 Lite", "M1808D2TG", "Xiaomi", "platina", "platina", "sdm660", "DT", 2018, "86518105"},
    {"Xiaomi", "Mi 8 Pro", "M1807E8A", "Xiaomi", "equuleus", "equuleus", "sdm845", "EC", 2018, "86831005"},
    {"Xiaomi", "Mi Max 3", "M1804E4A", "Xiaomi", "nitrogen", "nitrogen", "sdm636", "ED", 2018, "86385804"},
    {"Xiaomi", "Mi MIX 2S", "M1803D5XA", "Xiaomi", "polaris", "polaris", "sdm845", "DG", 2018, "86266204"},
    {"Xiaomi", "Mi MIX 3", "M1810E5A", "Xiaomi", "perseus", "perseus", "sdm845", "EE", 2018, "86331904"},
    {"Xiaomi", "Mi 9", "M1902F1G", "Xiaomi", "cepheus", "cepheus", "msmnile", "FA", 2019, "86822404"},
    {"Xiaomi", "Mi 9 Lite", "M1904F3BG", "Xiaomi", "pyxis", "pyxis", "sdm710", "FC", 2019, "86414104"},
    {"Xiaomi", "Mi 9 SE", "M1903F2G", "Xiaomi", "grus", "grus", "sdm710", "FB", 2019, "86054804"},
    {"Xiaomi", "Mi 9T", "M1903F10G", "Xiaomi", "davinci", "davinci", "sm7150", "FJ", 2019, "86236604"},
    {"Xiaomi", "Mi 9T Pro", "M1903F11G", "Xiaomi", "raphael", "raphael", "msmnile", "FK", 2019, "86360604"},
    {"Xiaomi", "Mi MIX 3 5G", "M1810E5GG", "Xiaomi", "andromeda", "andromeda", "msmnile", "EM", 2019, "86321204"},
    {"Xiaomi", "Mi Note 10", "M1910F4G", "Xiaomi", "tucana", "tucana", "sm7150", "FD", 2019, "86450604"},
    {"Xiaomi", "Mi 10", "M2001J2G", "Xiaomi", "umi_global", "umi", "sm8250", "JB", 2020, "86612004"},
    {"Xiaomi", "Mi 10 Lite 5G", "M2002J9G", "Xiaomi", "monet_global", "monet", "sm7250", "JI", 2020, "86047204"},
    {"Xiaomi", "Mi 10 Pro", "M2001J1G", "Xiaomi", "cmi_global", "cmi", "sm8250", "JA", 2020, "86844804"},
    {"Xiaomi", "Mi 10T", "M2007J3SY", "Xiaomi", "apollo_global", "apollo", "sm8250", "JD", 2020, "86339004"},
    {"Xiaomi", "Mi 10T Lite", "M2007J17G", "Xiaomi", "gauguin_global", "gauguin", "sm7225", "JS", 2020, "86424304"},
    {"Xiaomi", "Mi 10T Pro", "M2007J3SG", "Xiaomi", "apollopro_global", "apollo", "sm8250", "JD", 2020, "86946003"},
    {"Xiaomi", "Mi Note 10 Lite", "M2002F4LG", "Xiaomi", "toco_global", "toco", "sm6150", "FN", 2020, "86105704"},
    {"Xiaomi", "POCO F1", "M1805E10A", "Xiaomi", "beryllium", "beryllium", "sdm845", "EJ", 2018, "86851604"},
    {"Xiaomi", "POCO F2 Pro", "M2004J11G", "POCO", "lmi_global", "lmi", "sm8250", "JK", 2020, "86256204"},
    {"Xiaomi", "POCO M3", "M2010J19CG", "POCO", "citrus_global", "citrus", "sm6115", "JF", 2020, "86699205"},
    {"Xiaomi", "POCO X3 NFC", "M2007J20CG", "POCO", "surya_global", "surya", "sm7150", "JG", 2020, "86372404"},
    {"Xiaomi", "Redmi 7", "M1810F6LG", "xiaomi", "onc", "onc", "sdm432", "FL", 2019, "86372705"},
    {"Xiaomi", "Redmi 7A", "M1903C3EG", "Xiaomi", "pine", "pine", "sdm439", "CM", 2019, "86609405"},
    {"Xiaomi", "Redmi 8", "M1908C3IG", "Xiaomi", "olive", "olive", "sdm439", "CN", 2019, "86968005"},
    {"Xiaomi", "Redmi 8A", "M1908C3KG", "Xiaomi", "olivelite", "olivelite", "sdm439", "CP", 2019, "86104405"},
    {"Xiaomi", "Redmi Note 7", "M1901F7G", "xiaomi", "lavender", "lavender", "sdm660", "FG", 2019, "86320005"},
    {"Xiaomi", "Redmi Note 8", "M1908C3JG", "xiaomi", "ginkgo", "ginkgo", "sm6125", "CO", 2019, "86249105"},
    {"Xiaomi", "Redmi Note 8 Pro", "M1906G7G", "Redmi", "begonia", "begonia", "mt6785", "GG", 2019, "86381005"},
    {"Xiaomi", "Redmi Note 8T", "M1908C3XG", "xiaomi", "willow", "willow", "sm6125", "CX", 2019, "86826605"},
    {"Xiaomi", "Redmi 9", "M2004J19G", "Redmi", "lancelot_global", "lancelot", "mt6768", "JC", 2020, "86450105"},
    {"Xiaomi", "Redmi 9A", "M2006C3LG", "Redmi", "dandelion_global", "dandelion", "mt6765", "CD", 2020, "86697805"},
    {"Xiaomi", "Redmi 9C", "M2006C3MG", "Redmi", "angelica_global", "angelica", "mt6765", "CR", 2020, "86835204"},
    {"Xiaomi", "Redmi 9C NFC", "M2006C3MNG", "Redmi", "angelican_global", "angelican", "mt6765", "CS", 2020, "86134205"},
    {"Xiaomi", "Redmi Note 9", "M2003J15SG", "Redmi", "merlin_global", "merlin", "mt6768", "JO", 2020, "86685804"},
    {"Xiaomi", "Redmi Note 9 Pro", "M2003J6B2G", "Redmi", "joyeuse_global", "joyeuse", "sm6250", "JZ", 2020, "86720005"},
    {"Xiaomi", "Redmi Note 9S", "M2003J6A1G", "Redmi", "curtana_global", "curtana", "sm6250", "JW", 2020, "86503705"},
    {"Xiaomi", "POCO X3 Pro", "M2102J20SG", "POCO", "vayu_global", "vayu", "sm8150", "JU", 2021, "86236605"},
    {"Xiaomi", "Redmi Note 10 Pro", "M2101K6G", "Redmi", "sweet_global", "sweet", "sm7150", "KF", 2021, "86940005"},
    {"Xiaomi", "POCO F3", "M2012K11AG", "POCO", "alioth_global", "alioth", "sm8250", "KH", 2021, "86826105"},
    {"Xiaomi", "Mi 11 Lite 5G", "M2101K9G", "Xiaomi", "renoir_global", "renoir", "sm7350", "KI", 2021, "86339005"},
    {"Xiaomi", "POCO X4 Pro 5G", "2201116PG", "POCO", "veux_global", "veux", "sm6375", "KC", 2022, "86420106"},
    {"Xiaomi", "Redmi Note 11", "2201117TG", "Redmi", "spes_global", "spes", "sm6225", "GC", 2022, "86111106"}

};

inline const size_t DATABASE_SIZE = sizeof(device_database) / sizeof(device_database[0]);

inline const vector<string> CONST_TZ_LIST = { "Asia/Jakarta", "Asia/Jayapura", "Asia/Makassar" };

inline const vector<string> CONST_HOST_NAMES = {
    "bj-miui-ota", "builder", "buildhost", "c3-miui-ota",
    "c4-miui-ota", "c5-miui-ota", "compile-srv", "pangu-builder", "sg-miui-ota"
};

inline const vector<string> CONST_BOOT_REASONS = {
    "cold,powerkey", "reboot", "reboot,factory_reset",
    "reboot,long_press_pw", "reboot,ota", "reboot,powerkey",
    "reboot,recovery", "reboot,software_update", "reboot,userrequested", "reboot,userspace"
};

inline const vector<string> CONST_TARGET_PACKAGES = {
    "android.ext.services", "android.ext.shared", "com.android.bluetooth",
    "com.android.bluetoothmidiservice", "com.android.bookmarkprovider",
    "com.android.calllogbackup", "com.android.camera", "com.android.carrierdefaultapp",
    "com.android.chrome", "com.android.contacts", "com.android.deskclock",
    "com.android.dialer", "com.android.location.fused", "com.android.messaging",
    "com.android.onetimeinitializer", "com.android.phone", "com.android.providers.calendar",
    "com.android.providers.contacts", "com.android.providers.media", "com.android.providers.settings",
    "com.android.providers.telephony", "com.android.providers.userdictionary", "com.android.server.telecom",
    "com.android.settings.intelligence", "com.android.statementservice", "com.android.traceur",
    "com.android.vending", "com.google.android.configupdater", "com.google.android.ext.services",
    "com.google.android.ext.shared", "com.google.android.gms", "com.google.android.gsf",
    "com.google.android.syncadapters.calendar", "com.google.android.syncadapters.contacts",
    "com.google.android.webview", "com.google.android.googlequicksearchbox", "com.google.android.partnersetup",
    "com.google.android.setupwizard"
};

inline const vector<string> CONST_DATA_ONLY_TARGETS = { "io.github.jqssun.helium" };

inline const vector<string> CONST_TRICKY_TARGETS = {
    "com.android.chrome", "com.android.vending", "com.eltavine.duckdetector",
    "com.google.android.configupdater", "com.google.android.ext.services", "com.google.android.ext.shared",
    "com.google.android.gms", "com.google.android.gsf", "com.google.android.syncadapters.calendar",
    "com.google.android.syncadapters.contacts", "com.google.android.webview", "io.github.vvb2060.keyattestation",
    "io.github.jqssun.helium"
};

inline const vector<string> CONST_WIPE_ACCOUNT_DATA = {
    "/data/misc/device_config/*", "/data/misc/extauth/*", "/data/misc/keychain/*",
    "/data/misc/shared_relro/*", "/data/system/package_cache/*", "/data/system/sync/*",
    "/data/system/users/0/accounts.db*", "/data/system/users/0/app_idle_stats.xml",
    "/data/system/users/0/photo.png", "/data/system/users/0/registered_services/*",
    "/data/system/users/0/settings_ssaid.xml", "/data/system/users/0/wallpaper*",
    "/data/system_ce/0/accounts_ce.db*", "/data/system_de/0/accounts_de.db*"
};

inline const vector<string> CONST_WIPE_SYSTEM_DATA = {
    "/cache/*", "/cache/recovery/*", "/data/*.log", "/data/.magisk",
    "/data/.supersu", "/data/anr/*", "/data/app-ephemeral/*", "/data/app-staging/*",
    "/data/arrowos_updates/*", "/data/backup/pending/*.tmp", "/data/bootchart/*",
    "/data/clipboard/*", "/data/dontpanic/*.tmp", "/data/kernelpanics/*.tmp",
    "/data/last_alog", "/data/last_kmsg", "/data/local/tmp/*", "/data/log/*",
    "/data/mediadrm/*", "/data/misc/*.log", "/data/misc/adb/adb_keys",
    "/data/misc/audioserver/*", "/data/misc/audit/*", "/data/misc/bluetooth/dynamic_auto_coupling.conf",
    "/data/misc/bluedroid/bt_config.conf", "/data/misc/credstore/*", "/data/misc/dhcp/*",
    "/data/misc/gcov/*", "/data/misc/keystore/*", "/data/misc/location/*",
    "/data/misc/logd/*", "/data/misc/media/*", "/data/misc/miui/*",
    "/data/misc/net/*", "/data/misc/network_watchlist/*", "/data/misc/perfetto-traces/*",
    "/data/misc/profiles/*", "/data/misc/profman/*", "/data/misc/radio/*",
    "/data/misc/recovery/*", "/data/misc/sensors/*", "/data/misc/stats-*/*",
    "/data/misc/stats-data/*", "/data/misc/stats-service/*", "/data/misc/sysdata/*",
    "/data/misc/trace/*", "/data/misc/update_engine/*", "/data/misc/update_engine_log/*",
    "/data/misc/wifi/networkHistory.txt", "/data/misc/wifi/sockets/*", "/data/misc/wifi/wpa_supplicant.conf",
    "/data/misc/wmtrace/*", "/data/misc_ce/0/rollback/*", "/data/misc_de/0/rollback/*",
    "/data/mlog/*", "/data/ota/*", "/data/ota_package/*", "/data/preloads/*",
    "/data/property/*", "/data/resource-cache/*", "/data/rollback/*",
    "/data/rollback-observer/*", "/data/system/alarms.xml", "/data/system/appops/*",
    "/data/system/appops.xml", "/data/system/battery-history/*", "/data/system/batterystats-checkin.bin",
    "/data/system/batterystats-daily.xml", "/data/system/batterystats.bin", "/data/system/device_policies.xml",
    "/data/system/dropbox/*", "/data/system/graphicsstats/*", "/data/system/ifw/*",
    "/data/system/install_sessions/*", "/data/system/install_sessions.xml", "/data/system/job/jobs.xml",
    "/data/system/location/*", "/data/system/miui_dps/*", "/data/system/netpolicy/*",
    "/data/system/netstats/*", "/data/system/notification_log.db", "/data/system/package-dex-usage.list",
    "/data/system/package-usage.list", "/data/system/package-watchdog.xml", "/data/system/packages-warnings.xml",
    "/data/system/pinner/*", "/data/system/procstats/*", "/data/system/recent_images/*",
    "/data/system/recoverablekeystore/*", "/data/system/recoverablekeystore.db*", "/data/system/screen_on_time",
    "/data/system/sensors/settings.json", "/data/system/stats_companion/*", "/data/system/uiderrors.txt",
    "/data/system/urigrants.xml", "/data/system/usagestats/*", "/data/system/users/0/appsearch/*",
    "/data/system/users/0/recent_tasks/*", "/data/system/users/0/snapshots/*", "/data/system/users/0/usage_events/*",
    "/data/system/watchlist_report.db", "/data/tombstones/*", "/data/vendor/charge_logger/*",
    "/data/vendor/mac_addresses/*", "/data/vendor/mediadrm/*", "/data/vendor/miui/*",
    "/data/vendor/radio/*", "/data/vendor/thermal/*", "/data/vendor/wifi/*",
    "/data/vendor/wlan_logs/*"
};

inline const vector<string> CONST_WIPE_TRACKER_DATA = {
    "/storage/emulated/0/.[!.]*", "/storage/emulated/0/Alarms", "/storage/emulated/0/Android",
    "/storage/emulated/0/DCIM", "/storage/emulated/0/Download", "/storage/emulated/0/Fox",
    "/storage/emulated/0/LOST.DIR", "/storage/emulated/0/MIUI", "/storage/emulated/0/MT2",
    "/storage/emulated/0/Movies", "/storage/emulated/0/Music", "/storage/emulated/0/Musik",
    "/storage/emulated/0/Notifications", "/storage/emulated/0/Pictures", "/storage/emulated/0/Podcasts",
    "/storage/emulated/0/Ringtones", "/storage/emulated/0/Plus", "/storage/emulated/0/WhatsApp",
    "/storage/emulated/0/cache", "/storage/emulated/0/fufufu"
};

#endif
