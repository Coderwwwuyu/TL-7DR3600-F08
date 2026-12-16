import socket, time, os, subprocess, sys
R='/home/kali/fw/rootfs/tmp'
tag=str(int(time.time()))
subprocess.run(['bash','/home/kali/fw/restart_clean.sh'])
t0=time.time()
# wait for UDP 1060 to appear in ss
for _ in range(200):
    o=subprocess.run(['bash','-c','ss -lun 2>/dev/null | grep -c ":1060 "'],capture_output=True,text=True).stdout.strip()
    if o not in ('','0'): break
    time.sleep(0.1)
print('udp seen +%.2fs' % (time.time()-t0), flush=True)
time.sleep(0.2)
s=socket.socket(socket.AF_INET,socket.SOCK_DGRAM)
marker='timing_'+tag
s.sendto(('echo read; touch /tmp/%s\n'%marker).encode(), ('127.0.0.1',1060)); s.close()
t1=time.time()
for i in range(300):
    if os.path.exists(os.path.join(R,marker)):
        print('marker created after %.2fs (since udp seen +%.2fs)' % (time.time()-t1, time.time()-t0), flush=True)
        break
    time.sleep(0.05)
else:
    print('NO marker within 15s', flush=True)
