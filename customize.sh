#!/system/bin/sh

# Phase 1: Initialization
SKIPUNZIP=0

MOD_VER=$(grep '^version=' "$MODPATH/module.prop" | cut -d= -f2)
MOD_NAME=$(grep '^name=' "$MODPATH/module.prop" | cut -d= -f2)

ui_print '    __                                   '
ui_print '   / /   ____ __   _____  _________  ____'
ui_print '  / /   / __ `| | / / _ \/ ___/ __ \/ __ `'
ui_print ' / /___/ /_/ /| |/ /  __/ /  / / / / /_/ / '
ui_print '/_____/\__,_/ |___/\___/_/  /_/ /_/\__,_/  '
ui_print "                           [SPECTER CORE]     "
ui_print ' '
ui_print " Mod Name : $MOD_NAME"
ui_print " Version  : $MOD_VER"
ui_print ' '

# Phase 2: Environment Cleanup (Auto-Wipe)
ui_print '- CLEANING OLD TRACES & MODULES'

rm -rf /data/adb/ksu/bin/laverna_* 2>/dev/null
rm -f /data/adb/laverna.sh 2>/dev/null

if [ -d "/data/adb/modules/laverna" ] && [ "/data/adb/modules/laverna" != "$MODPATH" ]; then
    rm -rf "/data/adb/modules/laverna"
    ui_print '  [+] Old laverna module wiped completely...'
fi

ui_print '  [+] Environment sterilized... done'
ui_print ' '

# Phase 3: Wiring Logic & Permissions
ui_print '- CALIBRATING MODULE'

ui_print '  [+] Creating execution loops...'
cat <<EOF > "$MODPATH/post-fs-data.sh"
#!/system/bin/sh
exec "/data/adb/modules/laverna/bin/laverna_postfs"
EOF

cat <<EOF > "$MODPATH/service.sh"
#!/system/bin/sh
exec "/data/adb/modules/laverna/bin/laverna_svc"
EOF

ui_print '  [+] Generating stealth trigger...'
cat <<EOF > "/data/adb/laverna.sh"
#!/system/bin/sh
su -c "/data/adb/modules/laverna/bin/laverna_susfs \$@"
EOF

ui_print '  [+] Applying system permissions...'
set_perm_recursive "$MODPATH/bin" 0 0 0755 0755
set_perm "$MODPATH/post-fs-data.sh" 0 0 0755
set_perm "$MODPATH/service.sh" 0 0 0755

chmod 0700 "/data/adb/laverna.sh"

ui_print ' '

# Phase 4: Finalization
ui_print '- INSTALLATION COMPLETE'
ui_print "  [+] $MOD_NAME engine activated!"
ui_print "  [+] TRIGGER : sh /data/adb/laverna.sh"
ui_print ' '
