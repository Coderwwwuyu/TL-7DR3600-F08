#!/bin/bash
R=/home/kali/fw/rootfs
cp -f "$R/bin/dms" /home/kali/fw/dms.linkdown_patched.bak 2>/dev/null
cp -f "$R/bin/dms.orig" "$R/bin/dms"
echo "=== md5 after restore pristine ==="
md5sum "$R/bin/dms" "$R/bin/dms.orig" /home/kali/fw/binaries/dms
echo "=== run demo on pristine binary ==="
bash /home/kali/fw/demo_F08.sh
echo "=== dms alive? ==="
pgrep -af 'qemu-arm-static.*bin/dms' || echo "DMS DIED"
