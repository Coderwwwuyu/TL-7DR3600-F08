#!/bin/bash
# F-08 control runs with proper 20s wait for ATE thread processing
R=/home/kali/fw/rootfs
DMS=$R/bin/dms
BK=/home/kali/fw/dms.before_atectl3
cp -f $DMS $BK
TAG=$(date +%s)
wait_ate() { for i in $(seq 1 120); do ss -lun 2>/dev/null | grep -q ":1060 " && return 0; sleep 0.25; done; return 1; }
chk() { for i in $(seq 1 80); do [ -f "$1" ] && { echo "marker EXISTS: $1"; return 0; }; sleep 0.25; done; echo "no marker: $1"; return 1; }

bash /home/kali/fw/restart_clean.sh
wait_ate; echo "[C1] listener up pid $(pgrep -f 'qemu-arm-static /bin/dms' | tr '\n' ' ')"
python3 -c "import socket;s=socket.socket(socket.AF_INET,socket.SOCK_DGRAM);s.sendto(b'echo read; touch /tmp/ctl_c1_$TAG\n',('127.0.0.1',1061));s.close()"
chk $R/tmp/ctl_c1_$TAG || echo "[C1] RESULT: control fails as expected (closed port 1061)"

python3 - <<PY
p='$DMS'
d=bytearray(open(p,'rb').read())
off=0x49d2fc
d[off:off+4]=bytes.fromhex('1eff2fe1')
open(p,'wb').write(d)
print('[C2] patched FUN_004ad2fc @file 0x49d2fc -> bx lr')
PY
bash /home/kali/fw/restart_clean.sh
wait_ate
python3 -c "import socket;s=socket.socket(socket.AF_INET,socket.SOCK_DGRAM);s.sendto(b'echo read; touch /tmp/ctl_c2_$TAG\n',('127.0.0.1',1060));s.sendto(b'echo read; touch /tmp/ctl_c2b_$TAG\n',('127.0.0.1',1062));s.close()"
chk $R/tmp/ctl_c2_$TAG || echo "[C2] RESULT: control fails as expected (dispatcher patched)"
chk $R/tmp/ctl_c2b_$TAG || echo "[C2b] RESULT: control fails as expected (dispatcher patched)"

cp -f $BK $DMS
bash /home/kali/fw/restart_clean.sh
wait_ate
python3 -c "import socket;s=socket.socket(socket.AF_INET,socket.SOCK_DGRAM);s.sendto(b'echo read; touch /tmp/ctl_pos_$TAG\n',('127.0.0.1',1060));s.close()"
chk $R/tmp/ctl_pos_$TAG && echo "[POS] RESULT: marker exists -> positive re-check OK"
echo "[DONE] TAG=$TAG"
