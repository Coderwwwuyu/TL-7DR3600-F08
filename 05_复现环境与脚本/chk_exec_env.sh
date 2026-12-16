#!/bin/bash
PID=$(pgrep -f '^/usr/bin/qemu-arm-static /bin/dms$' | head -1)
echo "PID=$PID"
echo "=== exe / cmdline ==="
tr '\0' ' ' < /proc/$PID/cmdline; echo
readlink /proc/$PID/exe
echo "=== environ (root) ==="
echo kali | sudo -S cat /proc/$PID/environ 2>/dev/null | tr '\0' '\n' | sort | head -30
echo "=== any gdb/strace/ltrace attached? ==="
ls -l /proc/$PID/fd 2>/dev/null | grep -E 'gdb|strace' || echo "none"
pgrep -af 'gdb|strace|ltrace' | grep -v grep || echo "no debugger processes"
echo "=== qemu binaries md5 ==="
md5sum /usr/bin/qemu-arm-static /home/kali/fw/rootfs/usr/bin/qemu-arm-static 2>/dev/null
ls -l /home/kali/fw/rootfs/usr/bin/qemu-arm-static 2>/dev/null
echo "=== dms md5 ==="
md5sum /home/kali/fw/rootfs/bin/dms /home/kali/fw/rootfs/bin/dms.orig
echo "=== preload check ==="
echo kali | sudo -S grep -i 'preload\|PRELOAD' /proc/$PID/environ 2>/dev/null || echo "no preload env"
