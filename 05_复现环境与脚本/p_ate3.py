import socket, os, sys
rnd=sys.argv[1] if len(sys.argv)>1 else '0'
dst=sys.argv[2] if len(sys.argv)>2 else '127.0.0.1'
ports=[1060,1062]
res={}
for p in ports:
    cmd='echo read; touch /tmp/ate_v3_%s_%d' % (rnd,p)
    s=socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    try:
        s.sendto((cmd+'\n').encode(), (dst, p))
        res[p]='sent'
    except Exception as e:
        res[p]='ERR:'+repr(e)
    finally:
        s.close()
print(rnd, dst, res, flush=True)
