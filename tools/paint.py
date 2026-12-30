# Paints 32 boxes of chessmen so that a man on his square, seen from across the room, comes out as the right colour.
import json,struct,sys,numpy as np
from PIL import Image,ImageDraw
men=json.load(open('src/men.json'));S=1000
def cover(m):
    im=Image.new('1',(S,S));d=ImageDraw.Draw(im)
    for k,v in men[m]:
        if k=='p': d.polygon([c*S/100 for c in v],fill=1)
        else: x,y,r=[c*S/100 for c in v];d.ellipse([x-r,y-r,x+r,y+r],fill=1)
    return np.asarray(im).mean()
cv={m:cover(m) for m in men};print({k:round(float(v),3) for k,v in cv.items()})
C=np.array([cv['queen'],cv['rook'],cv['knight'],0,cv['bishop'],cv['knight'],cv['rook'],cv['queen']]);side=np.array([0,0,0,1,2,2,2,2])
w=open('build/game.wad','rb').read();n,o=struct.unpack('<ii',w[4:12]);pal=None
for i in range(n):
    p,s,nm=struct.unpack('<ii8s',w[o+16*i:o+16*i+16])
    if nm.rstrip(b'\0')==b'PLAYPAL': pal=np.frombuffer(w[p:p+14*768],np.uint8).reshape(14,256,3).astype(float)
T=(pal/255)**0.72                       # a wall of men is dimmer than a screen, so lift the dark end
lin=lambda c:np.clip(c,0,1)**2.2
gam=lambda c:np.clip(c,1e-6,1)**(1/2.2)
hist=np.bincount(np.fromfile(sys.argv[1],np.uint8),minlength=256).astype(float);W=np.full((14,256),.02);W[0]=(hist/hist.sum()*256)**.6+.15
X=T.reshape(-1,3);w8=W.reshape(-1);Y=lin(X);K=32;rng=np.random.default_rng(5)
best=None
A=np.zeros((8,3))                       # colour of man m = A[m] @ [black man, board, white man]
for m in range(8): A[m,1]=1-C[m]; A[m,side[m]]+=C[m] if m!=3 else 0
for trial in range(6):
    c=X[rng.choice(len(X),K,p=w8/w8.sum())];box=np.stack([lin(c*.35),lin(c),lin(np.clip(c*1.5+.05,0,1))],1)
    for it in range(60):
        col=gam(np.einsum('mk,bkc->bmc',A,box)).reshape(-1,3)
        d=((X[:,None]-col[None])**2*np.array([.8,1.2,.6])).sum(-1);a=d.argmin(1);e=(d.min(1)*w8).sum()
        for b in range(K):
            i=np.where(a//8==b)[0]
            if len(i)<3: box[b]=np.stack([lin(q) for q in (X[(d.min(1)*w8).argmax()]*np.array([.35,1,1.5])[:,None]).clip(0,1)]);continue
            m=a[i]%8;ww=np.sqrt(w8[i])/(Y[i].mean(1)+.02)**.6;M=np.vstack([A[m]*ww[:,None],np.array([[.25,-.25*1.0,0],[0,-.25,.25]])*0+np.eye(2,3)*0,.05*np.eye(3)]);R=np.vstack([Y[i]*ww[:,None],np.zeros((2,3)),.05*np.stack([box[b][0]*.8,box[b][1],np.clip(box[b][2]*1.1,0,1)])])
            s=np.linalg.lstsq(M,R,rcond=None)[0].clip(0,1)
            s[0]=np.minimum(s[0],s[1]*.45);s[2]=np.maximum(s[2],np.minimum(s[1]*1.7+.004,1));box[b]=s
    if best is None or e<best[0]: best=(e,box.copy());print(trial,e)
box=best[1];col=gam(np.einsum('mk,bkc->bmc',A,box)).reshape(-1,3)
d=((X[:,None]-col[None])**2*np.array([.8,1.2,.6])).sum(-1);a=d.argmin(1)
print('rms',np.sqrt((d.min(1)*w8).sum()/w8.sum()))
code=a.reshape(14,256)                  # box*8 + man
open('src/paint.h','w').write('static const uint8_t paint[14][256]={'+',\n'.join('{'+','.join(map(str,r))+'}' for r in code)+'};\n')
hx=lambda c:'#%02x%02x%02x'%tuple(int(round(v*255)) for v in gam(c))
json.dump([[hx(b[0]),hx(b[1]*1.16),hx(b[1]*.84),hx(b[2])] for b in box],open('src/boxes.json','w'))
