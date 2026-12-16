#!/bin/bash
for r in r1 r2 r3; do
  bash /home/kali/fw/restart_clean.sh >/dev/null 2>&1
  sleep 0.3
  python3 /home/kali/fw/p_ate3.py $r 127.0.0.1
  python3 /home/kali/fw/p_ate3.py ${r}_lan 192.168.1.1
  sleep 0.5
  ls /home/kali/fw/rootfs/tmp/ | grep ate_v3 | sort
done
