#!/bin/bash
echo "=== md5 ==="
md5sum /home/kali/fw/binaries/dms /home/kali/fw/rootfs/bin/dms /home/kali/fw/rootfs/bin/dms.orig /home/kali/fw/dms.before_atectl3 2>/dev/null
echo "=== sizes ==="
ls -la /home/kali/fw/binaries/dms /home/kali/fw/rootfs/bin/dms /home/kali/fw/rootfs/bin/dms.orig /home/kali/fw/dms.before_atectl3 2>/dev/null
echo "=== diff offsets count ==="
cmp -l /home/kali/fw/binaries/dms /home/kali/fw/rootfs/bin/dms 2>/dev/null | head -30
echo "=== bytes at 0x49d2fc (FUN_004ad2fc) ==="
xxd -s 0x49d2fc -l 16 /home/kali/fw/binaries/dms
xxd -s 0x49d2fc -l 16 /home/kali/fw/rootfs/bin/dms
echo "=== bytes at 0x3b2508 (linkDownBrLan?) ==="
xxd -s 0x3b2508 -l 16 /home/kali/fw/binaries/dms
xxd -s 0x3b2508 -l 16 /home/kali/fw/rootfs/bin/dms
echo "=== any other rootfs copies ==="
ls -d /home/kali/fw*/rootfs/bin/dms 2>/dev/null
