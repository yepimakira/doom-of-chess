#!/usr/bin/env python3
"""Rewrites a compiled WebAssembly program so that no arithmetic, logic or comparison instruction is left in it:
each one becomes a call to the chess function (cg_*) that works the answer out on chess boards.
Left alone, because they carry signals and decide nothing: loads, stores, moves, branches, calls, and shifts/masks by a
constant (in hardware terms those are wires)."""
import sys,struct,collections
OP={0x45:'eqz',0x46:'eq',0x47:'ne',0x48:'lts',0x49:'ltu',0x4a:'gts',0x4b:'gtu',0x4c:'les',0x4d:'leu',0x4e:'ges',0x4f:'geu',
0x67:'clz',0x68:'ctz',0x69:'popcnt',0x6a:'add',0x6b:'sub',0x6c:'mul',0x6d:'divs',0x6e:'divu',0x6f:'rems',0x70:'remu',0x71:'and',0x72:'or',0x73:'xor',0x74:'shl',0x75:'shrs',0x76:'shru',0x77:'rotl',0x78:'rotr',
0x50:'eqz64',0x51:'eq64',0x52:'ne64',0x53:'lts64',0x54:'ltu64',0x55:'gts64',0x56:'gtu64',0x57:'les64',0x58:'leu64',0x59:'ges64',0x5a:'geu64',
0x79:'clz64',0x7a:'ctz64',0x7c:'add64',0x7d:'sub64',0x7e:'mul64',0x7f:'divs64',0x80:'divu64',0x81:'rems64',0x82:'remu64',0x83:'and64',0x84:'or64',0x85:'xor64',0x86:'shl64',0x87:'shrs64',0x88:'shru64'}
def ul(b,i):
    r=s=0
    while 1:
        c=b[i];i+=1;r|=(c&127)<<s;s+=7
        if c<128: return r,i
def sl(b,i):
    r=s=0
    while 1:
        c=b[i];i+=1;r|=(c&127)<<s;s+=7
        if c<128: return (r-(1<<s) if c&64 else r),i
def eu(n):
    o=bytearray()
    while 1:
        c=n&127;n>>=7
        if n: o.append(c|128)
        else: o.append(c);return bytes(o)
def es(n):
    o=bytearray()
    while 1:
        c=n&127;n>>=7
        if (n==0 and not c&64) or (n==-1 and c&64): o.append(c);return bytes(o)
        o.append(c|128)
def skip(b,i):
    """returns end index of the instruction at i"""
    c=b[i];i+=1
    if c in(0x02,0x03,0x04):
        return sl(b,i)[1]
    if c in(0x0c,0x0d,0x10,0x20,0x21,0x22,0x23,0x24,0x25,0x26,0xd2): return ul(b,i)[1]
    if c==0x0e:
        n,i=ul(b,i)
        for _ in range(n+1): _,i=ul(b,i)
        return i
    if c==0x11: _,i=ul(b,i);return ul(b,i)[1]
    if c==0x1c:
        n,i=ul(b,i);return i+n
    if 0x28<=c<=0x3e: _,i=ul(b,i);return ul(b,i)[1]
    if c in(0x3f,0x40,0xd0): return i+1
    if c in(0x41,0x42): return sl(b,i)[1]
    if c==0x43: return i+4
    if c==0x44: return i+8
    if c==0xfc:
        s,i=ul(b,i)
        if s<8: return i
        if s in(8,10,12,14): _,i=ul(b,i);return ul(b,i)[1]
        return ul(b,i)[1]
    if c==0xfd:
        s,i=ul(b,i)
        if s<=11 or s in(92,93): _,i=ul(b,i);return ul(b,i)[1]
        if s in(12,13): return i+16
        if 21<=s<=34: return i+1
        if 84<=s<=91: _,i=ul(b,i);_,i=ul(b,i);return i+1
        return i
    return i
I,L_,F,D,V=0x7f,0x7e,0x7d,0x7c,0x7b
def sigs(S):
    p=S[1];c,q=ul(p,0);T=[]
    for _ in range(c):
        q+=1;n,q=ul(p,q);a=list(p[q:q+n]);q+=n;n,q=ul(p,q);r=list(p[q:q+n]);q+=n;T.append((a,r))
    p=S[2];c,q=ul(p,0);fn=[]
    for _ in range(c):
        l,q=ul(p,q);q+=l;l,q=ul(p,q);q+=l;q+=1;t,q=ul(p,q);fn.append(t)
    p=S[3];c,q=ul(p,0)
    for _ in range(c): t,q=ul(p,q);fn.append(t)
    G=[]
    if 6 in S:
        p=S[6];c,q=ul(p,0)
        for _ in range(c):
            G.append(p[q]);q+=2
            while p[q]!=0x0b: q=skip(p,q)
            q+=1
    return T,fn,G
class Types:
    """just enough of the validation algorithm to know what a select chooses between"""
    def __init__(s,T,fn,G,f,body,k):
        s.T,s.fn,s.G=T,fn,G;a,r=T[fn[f]];s.loc=list(a);n,q=ul(body,0)
        for _ in range(n): c,q=ul(body,q);s.loc+=[body[q]]*c;q+=1
        s.st=[];s.ct=[(0,r,False)]
    def constant(s,depth): # is the value this deep on the stack a constant?
        return len(s.st)-depth>s.ct[-1][0] and s.st[-1-depth]&0x100
    def pop(s,n=1):
        for _ in range(n):
            if len(s.st)>s.ct[-1][0]: s.st.pop()
            else: assert s.ct[-1][2]
    def dead(s): h,r,_=s.ct[-1];del s.st[h:];s.ct[-1]=(h,r,True)
    def step(s,b,k):
        c=b[k];st=s.st
        if c in(2,3,4):
            if c==4: s.pop()
            t,_=sl(b,k+1);r=[] if t==-64 else [t&127] if t<0 else s.T[t][1];a=s.T[t][0] if t>=0 else [];s.pop(len(a));s.ct.append((len(st),r,False));st+=a;return
        if c==5: h,r,_=s.ct[-1];del st[h:];s.ct[-1]=(h,r,False);return
        if c==0x0b:
            h,r,_=s.ct.pop();del st[h:];st+=r;return
        if c in(0,0x0c,0x0e,0x0f): s.dead();return
        if c==0x0d: s.pop();return
        if c in(0x10,0x11):
            t,_=ul(b,k+1)
            if c==0x10: t=s.fn[t]
            else: s.pop()
            a,r=s.T[t];s.pop(len(a));st+=r;return
        if c==0x1a: s.pop();return
        if c==0x1b:
            s.pop();t=st[-1]&0xff if len(st)>s.ct[-1][0] else I;s.pop(2);st.append(t);return t
        if c==0x20: st.append(s.loc[ul(b,k+1)[0]]);return
        if c==0x21: s.pop();return
        if c==0x22: s.pop();st.append(s.loc[ul(b,k+1)[0]]);return
        if c==0x23: st.append(s.G[ul(b,k+1)[0]]);return
        if c==0x24: s.pop();return
        if 0x28<=c<=0x35: s.pop();st.append({0x29:L_,0x2a:F,0x2b:D}.get(c,I if c<0x30 else L_));return
        if 0x36<=c<=0x3e: s.pop(2);return
        if c==0x3f: st.append(I);return
        if c==0x40: return
        if 0x41<=c<=0x44: st.append([I,L_,F,D][c-0x41]|0x100);return
        if c in(0x45,0x50): s.pop();st.append(I);return
        if 0x46<=c<=0x66: s.pop(2);st.append(I);return
        if 0x67<=c<=0xa6:
            t=I if c<0x79 else L_ if c<0x8b else F if c<0x99 else D
            un=c in(0x67,0x68,0x69,0x79,0x7a,0x7b) or 0x8b<=c<=0x91 or 0x99<=c<=0x9f
            s.pop(1 if un else 2);st.append(t);return
        if 0xa7<=c<=0xc4:
            s.pop();st.append(I if c<=0xab or c in(0xbc,0xc0,0xc1) else L_ if c<=0xb1 or c in(0xbd,0xc2,0xc3,0xc4) else F if c<=0xb6 or c==0xbe else D);return
        if c==0xfc:
            q,_=ul(b,k+1)
            if q<8: s.pop();st.append(I if q<4 else L_)
            else: s.pop(3)
            return
        if c==1: return
        if c==0xfd:
            q,_=ul(b,k+1)
            if q in(0,12): 
                if q==0:s.pop()
                st.append(V);return
            if q==11: s.pop(2);return
        raise SystemExit('type? %x %s'%(c,b[k:k+4].hex()))
def main(src,dst,report=False):
    b=open(src,'rb').read();i=8;secs=[]
    while i<len(b):
        t=b[i];n,j=ul(b,i+1);secs.append([t,b[j:j+n]]);i=j+n
    S={t:p for t,p in secs if t};names={}
    for t,p in secs:
        if t==0:
            n,j=ul(p,0)
            if p[j:j+n]==b'name':
                k=j+n
                while k<len(p):
                    sid=p[k];ln,q=ul(p,k+1);e=q+ln
                    if sid==1:
                        c,q=ul(p,q)
                        for _ in range(c):
                            ix,q=ul(p,q);l,q=ul(p,q);names[ix]=p[q:q+l].decode('latin1');q+=l
                    k=e
    nimp=0;p=S[2];c,q=ul(p,0)
    for _ in range(c):
        l,q=ul(p,q);q+=l;l,q=ul(p,q);q+=l;kind=p[q];q+=1
        assert kind==0;_,q=ul(p,q);nimp+=1
    byname={v:k for k,v in names.items()}
    T,fn,G=sigs(S);p=S[10];c,q=ul(p,0);out=bytearray(eu(c));st=collections.Counter();left=collections.Counter();mem=collections.Counter()
    for f in range(c):
        ln,q=ul(p,q);body=p[q:q+ln];q+=ln;nm=names.get(nimp+f,'')
        if 'cg' in nm.split('.')[0][:2] or nm.startswith('_ZL') or nm.startswith('_Z'):
            out+=eu(ln)+body;continue
        o=bytearray();n,k=ul(body,0)
        for _ in range(n): _,k=ul(body,k);k+=1
        ty=Types(T,fn,G,nimp+f,body,k);tmp=len(ty.loc);rest=body[ul(body,0)[1]:k]
        o+=eu(n+4)+rest+bytes([1,I,1,L_,1,F,1,D]);prev=None
        def call(fn):
            nonlocal o
            if 'cg_'+fn not in byname: raise SystemExit('missing cg_'+fn+' in '+nm)
            o+=b'\x10'+eu(byname['cg_'+fn])
        while k<len(body):
            e=skip(body,k);op=body[k];ins=body[k:e];fixed=ty.constant(0 if op<0x36 else 1) if 0x28<=op<=0x3e else 0;t=ty.step(body,k)
            if op in OP:
                w=OP[op];con=prev==0x41 or prev==0x42
                if con and w in('shl','shrs','shru','and','or','rotl','rotr','shl64','shrs64','shru64','and64','or64'): o+=ins;st['wire:'+w]+=1
                else: st[w+(':c' if con else '')]+=1;call(w)
            elif op==0x1b:
                n='select' if t==I else 'select64' if t==L_ else None;st[str(n)]+=1
                if n: call(n)
                else: o+=ins
            elif op in(0x0d,0x04) :
                if not(prev in OP and OP[prev] in('eqz','eq','ne','lts','ltu','gts','gtu','les','leu','ges','geu','eqz64','eq64','ne64','lts64','ltu64','gts64','gtu64','les64','leu64','ges64','geu64')): st['nonzero']+=1;call('nonzero')
                o+=ins
            elif 0x28<=op<=0x3e:
                a,z=ul(ins,1);off,_=ul(ins,z)
                if off==0 or fixed: o+=ins;mem['plain']+=1
                else: # base + offset is a sum too
                    mem['offset']+=1;v=None
                    if op>=0x36: v=tmp+{0x37:1,0x38:2,0x39:3}.get(op,0 if op<0x3c else 1);o+=b'\x21'+eu(v)
                    o+=b'\x41'+es(off-(1<<32) if off>=1<<31 else off);call('add')
                    if v is not None: o+=b'\x20'+eu(v)
                    o+=bytes([op])+eu(a)+b'\x00'
            else:
                if 0x5b<=op<=0xa6 or op in(0xa8,0xa9,0xaa,0xab,0xae,0xaf) or 0xb0<=op<=0xbf: left[(nm,hex(op))]+=1
                o+=ins
            prev=op;k=e
        out+=eu(len(o))+o
    res=bytearray(b[:8])
    for t,p in secs:
        if t==0: continue
        if t==10: p=bytes(out)
        res+=bytes([t])+eu(len(p))+p
    open(dst,'wb').write(res)
    if report: print(st.most_common());print(mem);print(collections.Counter(a for a,_ in left.elements()).most_common(60))
if __name__=='__main__': main(sys.argv[1],sys.argv[2],len(sys.argv)>3)
