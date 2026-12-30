# Lettering for the wall. Letters are drawn on a coarse grid, doubled, and their corners rounded off.
import struct,re
G={}
def font(src,h):
    f={}
    for block in src.strip('\n').split('\n\n'):
        rows=block.split('\n');cols=[r.split() for r in rows]
        for i,ch in enumerate(cols[0]): f[ch]=[cols[1+y][i] for y in range(h)]
    return f
BIG=font('''
A B C D E F G H I J
.###. ####. .#### ####. ##### ##### .#### #...# ### ..###
#...# #...# #.... #...# #.... #.... #.... #...# .#. ...#.
#...# #...# #.... #...# #.... #.... #.... #...# .#. ...#.
##### ####. #.... #...# ####. ####. #.### ##### .#. ...#.
#...# #...# #.... #...# #.... #.... #...# #...# .#. #..#.
#...# #...# #.... #...# #.... #.... #...# #...# .#. #..#.
#...# ####. .#### ####. ##### #.... .#### #...# ### .##..

K L M N O P Q R S T
#...# #... #...# #...# .###. ####. .###. ####. .#### #####
#..#. #... ##.## ##..# #...# #...# #...# #...# #.... ..#..
#.#.. #... #.#.# ##..# #...# #...# #...# #...# #.... ..#..
##... #... #.#.# #.#.# #...# ####. #...# ####. .###. ..#..
#.#.. #... #...# #..## #...# #.... #.#.# #.#.. ....# ..#..
#..#. #... #...# #..## #...# #.... #..#. #..#. ....# ..#..
#...# #### #...# #...# .###. #.... .##.# #...# ####. ..#..

U V W X Y Z ! ? . ,
#...# #...# #...# #...# #...# ##### # .###. .. ..
#...# #...# #...# #...# #...# ....# # #...# .. ..
#...# #...# #...# .#.#. .#.#. ...#. # ....# .. ..
#...# #...# #.#.# ..#.. ..#.. ..#.. # ..##. .. ..
#...# #...# #.#.# .#.#. ..#.. .#... # ..#.. .. .#
#...# .#.#. ##.## #...# ..#.. #.... . ..... ## .#
.###. ..#.. #...# #...# ..#.. ##### # ..#.. ## #.

0 1 2 3 4 5 6 7 8 9
.###. .#. .###. ####. ...#. ##### .###. ##### .###. .###.
#...# ##. #...# ....# ..##. #.... #.... ....# #...# #...#
#..## .#. ....# ....# .#.#. ####. #.... ...#. #...# #...#
#.#.# .#. ..##. .###. #..#. ....# ####. ...#. .###. .####
##..# .#. .#... ....# ##### ....# #...# ..#.. #...# ....#
#...# .#. #.... ....# ...#. #...# #...# ..#.. #...# ....#
.###. ### ##### ####. ...#. .###. .###. ..#.. .###. .###.

' " : ; - _ / ( ) + =
# #.# .. .. .... ..... ....# .# #. ..... ....
# #.# ## .# .... ..... ....# #. .# ..#.. ....
. ... ## .. .... ..... ...#. #. .# ..#.. ####
. ... .. .. #### ..... ..#.. #. .# ##### ....
. ... ## .# .... ..... .#... #. .# ..#.. ####
. ... ## .# .... ..... #.... #. .# ..#.. ....
. ... .. #. .... ##### #.... .# #. ..... ....

% # $ & * < > @ [ ] \\ ^
##..# .#.#. ..#.. .##.. ..... ...# #... .###. ### ### #.... ..#..
##..# .#.#. .#### #..#. #.#.# ..#. .#.. #...# #.. ..# #.... .#.#.
...#. ##### #.#.. #..#. .###. .#.. ..#. #.### #.. ..# .#... #...#
..#.. .#.#. .###. .##.. ##### #... ...# #.#.# #.. ..# ..#.. .....
.#... ##### ..#.# #.#.# .###. .#.. ..#. #.### #.. ..# ...#. .....
#..## .#.#. ####. #..#. #.#.# ..#. .#.. #.... #.. ..# ....# .....
#..## .#.#. ..#.. .##.# ..... ...# #... .###. ### ### ....# .....
''',7)
SMALL=font('''
A B C E H L M O R S T 0 1 2 3 4 5 6 7 8 9
.#. ##. .## ### #.# #.. #.# ### ##. .## ### ### .#. ##. ### #.# ### .## ### ### ###
#.# #.# #.. #.. #.# #.. ### #.# #.# #.. .#. #.# ##. ..# ..# #.# #.. #.. ..# #.# #.#
### ##. #.. ##. ### #.. ### #.# ##. .#. .#. #.# .#. .#. .## ### ##. ### .#. ### ###
#.# #.# #.. #.. #.# #.. #.# #.# #.# ..# .#. #.# .#. #.. ..# ..# ..# #.# .#. #.# ..#
#.# ##. .## ### #.# ### #.# ### #.# ##. .#. ### ### ### ### ..# ##. ### .#. ### ##.
''',5)
def width(t,f=BIG,sp=3): return sum(sp if c==' ' else len(f[c][0])+1 for c in t)
def write(px,x,y,t,ink,shade=None,f=BIG,sp=3):
    """px: dict (x,y)->colour"""
    x0=x
    for c in t:
        if c==' ': x+=sp;continue
        g=f[c]
        for j,r in enumerate(g):
            for i,v in enumerate(r):
                if v=='#':
                    px[x+i,y+j]=ink
        x+=len(g[0])+1
    if shade is not None:
        for (a,b),v in list(px.items()):
            if v==ink and y<=b<y+len(next(iter(f.values()))) and x0<=a<x and (a+1,b+1) not in px: px[a+1,b+1]=shade
def fine(px):
    """twice the size, with the corners of slanted strokes filled or cut (Scale2x)"""
    out={}
    for x,y in {(a+i,b+j) for a,b in px for i in(-1,0,1) for j in(-1,0,1)}:
        p=px.get((x,y));a,b,c,d=px.get((x,y-1)),px.get((x+1,y)),px.get((x-1,y)),px.get((x,y+1))
        q=[p]*4
        if c==a and c!=d and a!=b: q[0]=a
        if a==b and a!=c and b!=d: q[1]=b
        if d==c and d!=b and c!=a: q[2]=c
        if b==d and b!=a and d!=c: q[3]=d
        for k,v in enumerate(q):
            if v is not None: out[2*x+k%2,2*y+k//2]=v
    return out
def lettering(px,w,h): return picture(fine(px),2*w,2*h,scale=1)
def picture(px,w,h,lo=0,to=0,scale=2):
    """a DOOM patch from single-square pixels"""
    cols=[]
    for x in range(w):
        o=bytearray();y=0
        while y<h:
            if (x,y) in px:
                s=y
                while y<h and (x,y) in px and (y-s)*scale<120: y+=1
                run=bytes(px[x,k] for k in range(s,y) for _ in range(scale));o+=bytes([s*scale,len(run),run[0]])+run+bytes([run[-1]])
            else: y+=1
        o.append(255);cols+=[bytes(o)]*scale
    head=struct.pack('<hhhh',w*scale,h*scale,lo,to);at=len(head)+4*len(cols);ofs=b'';body=b'';seen={}
    for c in cols:
        if c not in seen: seen[c]=at+len(body);body+=c
        ofs+=struct.pack('<i',seen[c])
    return head+ofs+body
def unpicture(b):
    w,h,lo,to=struct.unpack('<hhhh',b[:8]);px={}
    for x in range(w):
        q=struct.unpack('<i',b[8+4*x:12+4*x])[0]
        while b[q]!=255:
            for k in range(b[q+1]): px[x,b[q]+k]=b[q+3+k]
            q+=b[q+1]+4
    return px,w,h
CHAPTERS=['OUTPOST OUTBREAK','MILITARY LABS','EVENT HORIZON','DOUBLE IMPACT','HYDROELECTRIC PLANT','RAILROADS','UNDER REALM']   # the last three start the second game at levels 1, 12 and 21
ITEMS=dict(M_NGAME='NEW GAME',M_OPTION='OPTIONS',M_LOADG='LOAD GAME',M_SAVEG='SAVE GAME',M_RDTHIS='HELP',M_QUITG='QUIT GAME',M_JKILL="PLEASE DON'T KILL ME!",M_ROUGH='WILL THIS HURT?',M_HURT='BRING ON THE PAIN.',M_ULTRA='EXTREME CARNAGE.',M_NMARE='MAYHEM!',M_ENDGAM='END GAME',M_MESSG='MESSAGES:',M_MSGON='ON',M_MSGOFF='OFF',M_DETAIL='DETAIL:',M_GDHIGH='HIGH',M_GDLOW='LOW',M_SCRNSZ='SCREEN SIZE',M_MSENS='MOUSE SPEED',M_SVOL='SOUND VOLUME',M_SFXVOL='EFFECTS',M_MUSVOL='MUSIC',
 WIOSTK='KILLS',WIOSTI='ITEMS',WISCRT2='SECRET',WITIME='TIME',WIPAR='PAR',WIPCNT='%',WICOLON=':',WIMINUS='-',WISUCKS='SLOW')
HEADS=dict(M_EPISOD='CHOOSE A CHAPTER',M_NEWG='NEW GAME',M_SKILL='CHOOSE A SKILL LEVEL',M_OPTTTL='OPTIONS',M_PAUSE='PAUSED',WIF='FINISHED',WIENTER='ENTERING')
HELP=['MOVE          W S / ARROWS','LOOK          MOUSE / ARROWS','SIDESTEP      A D','RUN           SHIFT','FIRE          SPACE / CLICK','OPEN DOORS    E','WEAPONS       1 - 7','MAP           TAB','MENU          ESC, ENTER']
CREDIT=['FREE GAME DATA MADE BY THE','FREEDOOM PROJECT.','','OPEN-SOURCE ENGINE, PLAYED','ON CHESS BOARDS.','','FREEDOOM.GITHUB.IO']
NAME='DOOM OF CHESS'
def redraw(L,deh):
    """L: dict of lumps, deh: Freedoom's list of texts. Returns the replacements."""
    pal=L['PLAYPAL'][:768];P=[tuple(pal[3*i:3*i+3]) for i in range(256)]
    near=lambda *c:min(range(256),key=lambda i:sum((a-b)**2 for a,b in zip(P[i],c)))
    white,gold,black,grey=near(255,255,255),near(255,214,60),near(0,0,0),near(190,190,190);out={}
    def label(t,ink):
        px={};write(px,0,0,t,ink,black);return lettering(px,width(t),8)
    for k,t in ITEMS.items(): out[k]=label(t,white)
    for k,t in HEADS.items(): out[k]=label(t,gold)
    levels=re.findall(r'^HUSTR_(E\dM\d|\d+) = \w+: (.*)$',deh,re.M);assert len(levels)==68
    for k,t in levels: out['WILV%d%d'%(int(k[1])-1,int(k[3])-1) if k[0]=='E' else 'CWILV%02d'%(int(k)-1)]=label(t.upper(),white)
    for i,t in enumerate(CHAPTERS): out['M_EPI%d'%(i+1)]=label(t,white)
    for i in range(10):                 # figures keep one width so that columns line up
        px={};g=BIG[str(i)];write(px,(5-len(g[0]))//2,0,str(i),white,black);out['WINUM%d'%i]=lettering(px,6,8)
        for name,ink in(('STGNUM',near(90,90,90)),('STYSNUM',near(255,255,115))):
            px={};write(px,0,0,str(i),ink,None,SMALL);out[name+str(i)]=lettering(px,4,5)
    for c in range(33,96):
        ch=chr(c);px={};write(px,0,0,ch if ch in BIG else '?',white,black);out['STCFN%03d'%c]=lettering(px,width(ch if ch in BIG else '?'),9)
    for i in range(10): out['STTNUM%d'%i]=out['WINUM%d'%i]
    out['STTPRCNT']=label('%',white);out['STTMINUS']=label('-',white)
    slot=near(38,38,38);edge=near(120,120,120)
    for k in('M_LSLEFT','M_LSCNTR','M_LSRGHT'):
        out[k]=picture({(x,y):edge if y==8 or (k=='M_LSLEFT' and x==0) or (k=='M_LSRGHT' and x==3) else slot for x in range(4) for y in range(9)},4,9,2,9)
    # status bar: clear room for labels that can be read
    px,w,h=unpicture(L['STBAR']);dark=near(38,38,38)
    def clear(px,x0,x1,y0,y1):
        for x in range(x0,x1):
            for y in range(y0,y1): px[x,y]=dark
    def tag(px,cx,y,t,ink=grey):
        q={};write(q,0,0,t,ink,None,SMALL)
        x0=cx-(4*len(t)-1)//2
        for (x,yy),v in fine(q).items(): px[2*x0+x,2*y+yy]=v
    for x0,x1,cx,t in((4,46,12,'AMMO'),(52,102,38,'HEALTH'),(182,234,103,'ARMOR')): clear(px,x0,x1,18,32);tag(px,cx,10,t)
    clear(px,247,320,2,30)
    clear(px,106,140,2,30)              # weapon numbers; the bar puts this back under a number before drawing it
    for cx,y,t in((125,2,'B'),(143,2,'S'),(125,9,'R'),(143,9,'C')): tag(px,cx,y,t)
    out['STBAR']=picture(px,w,h,scale=1)
    px,w,h=unpicture(L['STARMS']);clear(px,2,w-2,2,30);out['STARMS']=picture(px,w,h,scale=1)
    # full pages
    flat=L['FLOOR4_8'];shade=L['COLORMAP'][20*256:21*256]
    def page(title,lines,columns=False):
        px={(x,y):shade[flat[(y&63)*64+(x&63)]] for x in range(320) for y in range(200)}
        def put(x,y,t,ink):
            q={};write(q,x,y,t,ink,black);px.update({p:v for p,v in fine(q).items() if 0<=p[0]<320 and 0<=p[1]<200})
        put((160-width(title))//2,4,title,gold)
        for i,t in enumerate(lines):
            y=17+i*9
            if columns: put(4,y,t[:14].strip(),gold);put(72,y,t[14:],white)
            else: put((160-width(t))//2,y,t,white)
        return picture(px,320,200,scale=1)
    out['HELP1']=page('HELP',HELP,True);out['HELP2']=out['CREDIT']=page(NAME,CREDIT)
    # the name of the game, on the menu and on the title picture
    def name(ink):
        px={};write(px,1,0,NAME,ink,black);return fine(fine(px)),4*(width(NAME)+1),32
    out['M_DOOM']=picture(*name(gold),scale=1)
    px,w,h=unpicture(L['TITLEPIC']);old,ow,oh=unpicture(L['M_DOOM'])
    hole={(x+80,y+18) for x,y in old};hole|={(x+a,y+b) for x,y in hole for a in(-2,-1,0,1,2) for b in(-2,-1,0,1,2)}
    hole={(x,y) for x,y in hole if 0<=x<w and 0<=y<h}
    rgb={p:P[c] for p,c in px.items()};todo=set(hole)
    while todo:                         # paint the old logo over from its edges inwards
        ring={}
        for x,y in todo:
            q=[rgb[x+a,y+b] for a in(-1,0,1) for b in(-1,0,1) if (x+a,y+b) in rgb and (x+a,y+b) not in todo]
            if q: ring[x,y]=tuple(sum(v[k] for v in q)/len(q) for k in range(3))
        rgb.update(ring);todo-=set(ring)
    for p in hole: px[p]=near(*rgb[p])
    q,nw,nh=name(gold);px.update({((w-nw)//2+x,22+y):v for (x,y),v in q.items()})
    out['TITLEPIC']=picture(px,w,h,scale=1)
    for t in HELP: assert 72+width(t[14:])<=160,t
    for t in CREDIT: assert width(t)<=158,(t,width(t))
    return out
