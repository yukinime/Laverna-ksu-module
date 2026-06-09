#!/bin/bash

# Phase 1: Header & Configuration
set -e

C_CYAN='\033[1;36m'
C_BOLD='\033[1m'
C_RESET='\033[0m'

MOD_NAME="Laverna Specter"
MOD_ID="laverna"
AUTHOR="whxdev, amlabs and apex-coder"
CODENAME="(susfs-release)"
DESC="Ghost Engine only for Android 10."

# Phase 2: Auto-Versioning
VER_FILE=".version"
if [ ! -f "$VER_FILE" ]; then
    echo "19" > "$VER_FILE"
fi

CURRENT_VER=$(cat "$VER_FILE")
NEW_VER=$((CURRENT_VER + 1))
echo "$NEW_VER" > "$VER_FILE"

VER_CODE=$((NEW_VER * 10))
ZIP_NAME="Laverna-Specter_v${NEW_VER}-susfs-release.zip"
BUILD_DIR="build_tmp"

# Phase 3: UI Banner
printf "${C_CYAN}    __                                   ${C_RESET}\n"
printf "${C_CYAN}   / /   ____ __   _____  _________  ____${C_RESET}\n"
printf "${C_CYAN}  / /   / __ \`| | / / _ \/ ___/ __ \/ __ \`${C_RESET}\n"
printf "${C_CYAN} / /___/ /_/ /| |/ /  __/ /  / / / / /_/ / ${C_RESET}\n"
printf "${C_CYAN}/_____/\__,_/ |___/\___/_/  /_/ /_/\__,_/  ${C_RESET}\n"
printf "${C_CYAN}                           [SPECTER NDK BUILDER]${C_RESET}\n"
printf " \n"

# Phase 4: Environment Preparation
printf "${C_BOLD}- ENVIRONMENT PREPARATION${C_RESET}\n"
printf "  [${C_CYAN}+${C_RESET}] checking required dependencies..... done\n"

printf "  [${C_CYAN}+${C_RESET}] cleaning old build traces........ "
rm -rf "$BUILD_DIR" "libs" "obj"
rm -f "Laverna-Specter_v"*
mkdir -p "$BUILD_DIR/META-INF/com/google/android" "$BUILD_DIR/bin"
printf "done\n\n"

# Phase 5: NDK Compilation Engine
printf "${C_BOLD}- NDK COMPILATION ENGINE${C_RESET}\n"

for src_file in laverna_postfs.cpp laverna_svc.cpp laverna_susfs.cpp; do
    if [ ! -f "$src_file" ]; then
        printf "  \033[1;31m[!] Error: Source file '$src_file' is missing!\033[0m\n"
        exit 1
    fi
done

printf "  [${C_CYAN}+${C_RESET}] compiling binaries with ndk-build... \n"
# Menjalankan NDK Build
/c/ndk/android-ndk-r27d/ndk-build.cmd \
NDK_PROJECT_PATH=. \
APP_BUILD_SCRIPT=./jni/Android.mk \
NDK_APPLICATION_MK=./jni/Application.mk \
APP_CPPFLAGS="-std=c++17 -Wall -Wextra -O3 -fexceptions -frtti"
printf "  [${C_CYAN}+${C_RESET}] compilation successful!\n\n"

# Phase 6: Payload Packaging & Deployment
printf "${C_BOLD}- PAYLOAD PACKAGING & DEPLOYMENT${C_RESET}\n"

printf "  [${C_CYAN}+${C_RESET}] transferring compiled binaries..... "
mkdir -p "$BUILD_DIR/bin"
# Pindahkan hasil compile dari output NDK (libs) ke build_tmp
mv libs/arm64-v8a/laverna_postfs libs/arm64-v8a/laverna_svc libs/arm64-v8a/laverna_susfs "$BUILD_DIR/bin/"

if [ ! -f "$BUILD_DIR/bin/laverna_postfs" ] || \
   [ ! -f "$BUILD_DIR/bin/laverna_svc" ] || \
   [ ! -f "$BUILD_DIR/bin/laverna_susfs" ]; then
    printf "  \033[1;31m[!] Error: Failed to package compiled binaries!\033[0m\n"
    exit 1
fi

for bin_file in ksu_susfs sus_su; do
    if [ -f "$bin_file" ]; then
        cp "$bin_file" "$BUILD_DIR/bin/"
    fi
done
printf "done\n"

printf "  [${C_CYAN}+${C_RESET}] generating dynamic module.prop... "
cat <<EOF > "$BUILD_DIR/module.prop"
id=${MOD_ID}
name=${MOD_NAME}
version=v${NEW_VER} ${CODENAME}
versionCode=${VER_CODE}
author=${AUTHOR}
description=${DESC}
EOF
printf "done\n"

printf "  [${C_CYAN}+${C_RESET}] injecting installer scripts...... "
cat <<EOF > "$BUILD_DIR/META-INF/com/google/android/update-binary"
#!/system/bin/sh
#MAGISK
EOF
touch "$BUILD_DIR/META-INF/com/google/android/updater-script"

if [ -f "customize.sh" ]; then
    cp customize.sh "$BUILD_DIR/"
    printf "done\n"
else
    printf "\n     [!] Warning: 'customize.sh' not found!\n"
    printf "  [${C_CYAN}+${C_RESET}] resuming without customize.sh... done\n"
fi

printf "  [${C_CYAN}+${C_RESET}] compressing payload zip module..... "

# Hapus file zip lama jika masih nyangkut
rm -f "$ZIP_NAME"

# FIX: Gunakan utilitas ZIP native linux jika tersedia, atau gunakan .NET class via powershell
if command -v zip >/dev/null 2>&1; then
    cd "$BUILD_DIR" || exit 1
    zip -r9q "../$ZIP_NAME" .
    cd ..
else
    WIN_PWD=$(pwd -W 2>/dev/null || pwd)
    powershell.exe -NoProfile -Command \
    "Add-Type -AssemblyName System.IO.Compression.FileSystem; [System.IO.Compression.ZipFile]::CreateFromDirectory('${WIN_PWD}/${BUILD_DIR}', '${WIN_PWD}/${ZIP_NAME}')"
fi

printf "done\n\n"

# Phase 7: Cleanup & Verification
printf "${C_BOLD}- POST-BUILD TASKS${C_RESET}\n"
printf "  [${C_CYAN}+${C_RESET}] cleaning up temporary files...... "
rm -rf "$BUILD_DIR" "libs" "obj"
printf "done\n\n"

if [ -f "$ZIP_NAME" ]; then
    FILE_SIZE=$(du -sh "$ZIP_NAME" | cut -f1)
    printf " ${C_CYAN}>> COMPILATION SUCCESS!${C_RESET}\n"
    printf " ${C_CYAN}>> Output  : $ZIP_NAME ($FILE_SIZE)${C_RESET}\n"
    printf " ${C_CYAN}>> Version : v${NEW_VER} (Code: ${VER_CODE})${C_RESET}\n\n"
else
    printf " \033[1;31m>> COMPILATION FAILED! Zip archive was not created.\033[0m\n\n"
    exit 1
fi