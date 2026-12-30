# puts the program, the data and the page together in index.html
import zlib,base64,os,struct,json
import numpy as np
def z(b):
    c=zlib.compressobj(9,zlib.DEFLATED,-15);return base64.b64encode(c.compress(b)+c.flush()).decode()
# Level tables are stored column by column, low bytes first, then high bytes. In a column marked 1 each number is the step from the one before.
COLUMNS=dict(THINGS='00000',LINEDEFS='1111111',VERTEXES='11',SEGS='110100',SSECTORS='11',NODES='1'*14,BLOCKMAP='1')
def columns(w):
    d=np.frombuffer(w,'u1').copy();n,o=struct.unpack('<ii',w[4:12]);done=set()
    for i in range(n):
        p,s,nm=struct.unpack('<ii8s',w[o+16*i:o+16*i+16]);c=COLUMNS.get(nm.split(b'\0')[0].decode())
        if not c or p in done: continue
        done.add(p);assert s%(2*len(c))==0;a=np.frombuffer(w[p:p+s],'<u2').reshape(-1,len(c));q=p
        for k,step in enumerate(c):
            v=a[:,k];v=np.diff(v,prepend=np.uint16(0)).astype('u2') if step=='1' else v
            for b in(v&255,v>>8): d[q:q+len(a)]=b;q+=len(a)
    return d.tobytes()
s=open('src/page.html').read()
for k,v in {'@FILES@':open('src/files.js').read(),'@WASM@':z(open('build/chess.wasm','rb').read()),'@DATA@':z(columns(open('build/game.wad','rb').read())),'@COLUMNS@':json.dumps(COLUMNS),'@BOXES@':open('src/boxes.json').read(),'@MEN@':open('src/men.json').read().replace('\n','')}.items(): s=s.replace(k,v)
s=s.replace('Texts in LICENSES.txt, complete source in source.txt, both beside this page.','Texts in LICENSES.txt, complete source in this repository.')
open('index.html','w').write(s)
open('LICENSES.txt','w').write('GAME DATA (Freedoom 0.13.0, https://freedoom.github.io)\n\n'+open('src/FREEDOOM-COPYING.txt').read()+'\n\nENGINE (doomgeneric, https://github.com/ozkl/doomgeneric) AND THE CHANGES MADE HERE\n\n'+open('engine/LICENSE').read())
print(os.path.getsize('index.html'),'bytes')
