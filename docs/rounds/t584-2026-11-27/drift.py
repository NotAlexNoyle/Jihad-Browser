import re,sys
for r in sys.argv[1:]:
    E=[]
    for l in open(r+'-omx.txt',errors='replace'):
        m=re.match(r'(\d+) (\d+) ETB ts=(\d+) len=(\d+).*snd w=(-?\d+) dev=(-?\d+) line=(-?\d+) rate=(\d+) age=(-?\d+)',l)
        if not m: continue
        wall,mono,ts,ln,w,dev,line,rate,age=map(int,m.groups())
        k=1000/rate
        E.append((mono/1000, ts, (w-line-dev)*k+age/1000, dev*k, w*k, age/1000, line*k))
    t0=E[0][0]
    print('===',r,'(per second: the picture clock ts-wall | the sound heard-wall | lead=ts-heard | w-wall | dev | line; medians)')
    per={}
    for mono,ts,heard,dev,w,age,line in E: per.setdefault(int((mono-t0)//1000),[]).append((ts-(mono-t0), heard-(mono-t0), ts-heard, w-(mono-t0), dev, line))
    med=lambda a: sorted(a)[len(a)//2]
    for s,v in sorted(per.items()):
        print('%2d s: ts-wall %5d | heard-wall %5d | lead %4d (min %4d max %4d) | w-wall %5d | dev %4d | line %3d | n %d'%(s,med([x[0] for x in v]),med([x[1] for x in v]),med([x[2] for x in v]),min(x[2] for x in v),max(x[2] for x in v),med([x[3] for x in v]),med([x[4] for x in v]),med([x[5] for x in v]),len(v)))
