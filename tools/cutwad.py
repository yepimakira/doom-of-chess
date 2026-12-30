# Joins the two Freedoom games into one file: every level, one copy of what they share, no sounds, no music.
# usage: cutwad.py freedoom1.wad freedoom2.wad build/game.wad
import struct,sys,re,os
def read(src):
    d=open(src,'rb').read();n,o=struct.unpack('<ii',d[4:12]);L=[]
    for i in range(n):
        p,s,nm=struct.unpack('<ii8s',d[o+16*i:o+16*i+16]);L.append((nm.split(b'\0')[0].decode(),d[p:p+s] if s else b''))
    return L
A,B=read(sys.argv[1]),read(sys.argv[2]);da,db=dict(A),dict(B)
MAP=re.compile(r'E\dM\d|MAP\d\d');PARTS=('THINGS','LINEDEFS','SIDEDEFS','VERTEXES','SEGS','SSECTORS','NODES','SECTORS','REJECT','BLOCKMAP')
def split(L):
    """levels, and everything else"""
    maps=[];rest=[];i=0
    while i<len(L):
        if MAP.fullmatch(L[i][0]):
            assert tuple(a for a,_ in L[i+1:i+11])==PARTS,L[i][0]
            maps+=L[i:i+11];i+=11
        else: rest.append(L[i]);i+=1
    return maps,rest
ma,ra=split(A);mb,rb=split(B)
def textures(L):
    pn=L['PNAMES'];n=struct.unpack('<i',pn[:4])[0];names=[pn[4+8*k:12+8*k].split(b'\0')[0].decode().upper() for k in range(n)]
    out={}
    for b in (L[k] for k in('TEXTURE1','TEXTURE2') if k in L):
        c=struct.unpack('<i',b[:4])[0]
        for q in struct.unpack('<%di'%c,b[4:4+4*c]):
            nm=b[q:q+8].split(b'\0')[0].decode();w,h=struct.unpack('<hh',b[q+12:q+16]);k=struct.unpack('<h',b[q+20:q+22])[0]
            out.setdefault(nm,(w,h,[(x,y,names[p]) for x,y,p in (struct.unpack('<hhh',b[q+22+10*z:q+28+10*z]) for z in range(k))]))
    return out
ta,tb=textures(da),textures(db)
assert ta.keys()==tb.keys()
other={k:'Z'+k[1:] for k in ta if ta[k]!=tb[k]};assert not set(other.values())&set(ta)   # same name, another picture in the second game
tex=dict(ta);tex.update({v:tb[k] for k,v in other.items()})
def rename(b):
    b=bytearray(b)
    for k in range(0,len(b),30):
        for q in(4,12,20):
            v=other.get(b[k+q:k+q+8].split(b'\0')[0].decode().upper())
            if v: b[k+q:k+q+8]=v.encode().ljust(8,b'\0')
    return bytes(b)
mb=[(a,rename(b) if a=='SIDEDEFS' else b) for a,b in mb]
used={'-'}
for a,b in ma+mb:
    if a=='SIDEDEFS': used|={b[k+q:k+q+8].split(b'\0')[0].decode().upper() for k in range(0,len(b),30) for q in(4,12,20)}
assert not used-{'-'}-set(tex),used-set(tex)
anim=re.compile(r'[SZ]W[12]|BLODGR|BLODRIP|FIRE|GSTFONT|ROCKRED|SFALL|WFALL|DBRAIN|SLADRIP|BFALL|[SZ]KY')
first=next(iter(tex))
usedp={p for k,t in tex.items() if k in used or k==first or anim.match(k) for _,_,p in t[2]};base=tex[first][2][0][2]
names=sorted(usedp);at={p:i for i,p in enumerate(names)}
body=b'';ofs=[]
for k,(w,h,ps) in tex.items():          # a texture that no level shows borrows a kept patch
    ofs.append(4+4*len(tex)+len(body));body+=struct.pack('<8sihhih',k.encode(),0,w,h,0,len(ps))+b''.join(struct.pack('<hhhhh',x,y,at.get(p,at[base]),1,0) for x,y,p in ps)
made={'TEXTURE1':struct.pack('<i',len(tex))+struct.pack('<%di'%len(ofs),*ofs)+body,'PNAMES':struct.pack('<i',len(names))+b''.join(p.encode().ljust(8,b'\0') for p in names)}
drop=lambda a:(a.startswith(('DS','DP')) and a!='DPLAY') or a.startswith('D_') or a in('GENMIDI','DMXGUS','DEHACKED','ENDOOM') or a.startswith('DEMO') or a=='TEXTURE2'
# what only the second game has goes to the end of the same part of the list
area=lambda L:[(m,a,b) for m,(a,b) in zip(__import__('itertools').accumulate(L,lambda m,x:x[0][0] if re.fullmatch(r'[SPF]_START',x[0]) else '' if re.fullmatch(r'[SPF]_END',x[0]) else m,initial=''),L)]
inp={a for m,a,b in area(ra) if m=='P'}|{a for m,a,b in area(rb) if m=='P'}
extra={}
have={a for a,_ in ra}
for m,a,b in area(rb):
    if a not in have and not re.fullmatch(r'[SPF]\d?_(START|END)',a): extra.setdefault(m,[]).append((a,b))
rest=[]
for m,a,b in area(ra):
    if re.fullmatch(r'[SPF]_END',a): rest+=extra.pop(a[0],[])
    rest.append((a,b))
rest+=extra.pop('',[]);assert not extra,extra.keys()
for a,b in rest: assert a in made or a not in db or b==db[a] or a=='TITLEPIC' or drop(a),a
rest=[(a,made.get(a,b)) for a,b in rest if not drop(a) and not (a in inp and b and a.upper() not in usedp)]
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from letters import redraw
new=redraw(dict(rest),da['DEHACKED'].decode('latin1'))
rest=[(a,new.pop(a,b)) for a,b in rest];rest+=[(a,new.pop(a)) for a in('M_EPI5','M_EPI6','M_EPI7')]
assert not new,list(new)
out=bytearray(b'IWAD'+b'\0'*8);same={}
order=rest[:1]+ma+mb+rest[1:];kind=lambda x:PARTS.index(x[0])+1 if x[0] in PARTS else 0
for a,b in sorted(order,key=kind):      # lumps of one kind lie side by side, which packs better
    if b and b not in same:
        while len(out)&3: out.append(0)
        same[b]=len(out);out+=b
dr=[struct.pack('<ii8s',same.get(b,0),len(b),a.encode()) for a,b in order]
while len(out)&3: out.append(0)
out[4:12]=struct.pack('<ii',len(dr),len(out));out+=b''.join(dr)
open(sys.argv[3],'wb').write(out);print(len(dr),'lumps',len(out),'bytes,',len(names),'patches,',len(tex),'textures')
