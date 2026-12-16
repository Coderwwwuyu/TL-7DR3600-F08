#!/bin/bash
# restart dms with a clean /tmp working area
SUDO() { echo kali | sudo -S "$@" 2>/dev/null; }
R=/home/kali/fw/rootfs
SUDO pkill -9 -f '[q]emu-arm-static.*bin/dms'
sleep 0.5
for i in 0 1 2 3 4 5 6 7; do
  ip link show veth$i >/dev/null 2>&1 || SUDO ip link add veth$i type dummy
  SUDO ip link set veth$i up
done
ip link show br-lan >/dev/null 2>&1 || SUDO ip link add br-lan type bridge
SUDO ip link set br-lan up
SUDO ip addr add 192.168.1.1/24 dev br-lan 2>/dev/null
ip link show pppoe-internet >/dev/null 2>&1 || SUDO ip link add pppoe-internet type dummy
SUDO ip link set pppoe-internet up

# clean runtime state, keep required dirs
SUDO rm -rf $R/tmp/etc $R/tmp/run $R/tmp/log $R/tmp/lock $R/tmp/*.lock 2>/dev/null
mkdir -p $R/tmp/run $R/tmp/log $R/tmp/lock $R/tmp/etc 2>/dev/null
SUDO chmod 777 $R/tmp $R/tmp/run $R/tmp/log $R/tmp/lock $R/tmp/etc 2>/dev/null
SUDO rm -f /tmp/dms_out5.log

cd $R
SUDO sh -c "cd $R && nohup chroot . /usr/bin/qemu-arm-static /bin/dms >/tmp/dms_out5.log 2>&1 &"
for i in $(seq 1 40); do
  ss -ltn 2>/dev/null | grep -q ':80 ' && exit 0
  sleep 0.25
done
exit 1
