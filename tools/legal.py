# Dresses each traced board in real chessmen and asks python-chess (an independent rules engine) two things:
# is the position legal, and do the rooks reach exactly the squares the program said they reach?
import chess,random,collections
Q,R,B,N,P=chess.QUEEN,chess.ROOK,chess.BISHOP,chess.KNIGHT,chess.PAWN
def bits(x): return [i for i in range(64) if x>>i&1]
def dress(rooks,men,kings):
    for t in range(400):
        b=chess.Board(None);b.set_piece_at(kings[0],chess.Piece(chess.KING,True));b.set_piece_at(kings[1],chess.Piece(chess.KING,False))
        left={c:{'big':[R,R],'small':[B,B,N,N],'pawns':8,'n':15} for c in(True,False)};ok=True
        rs=rooks[:];random.shuffle(rs);ms=men[:];random.shuffle(ms)
        for s in rs:
            cs=[c for c in(True,False) if left[c]['n'] and (left[c]['big'] or left[c]['pawns'])]
            if len(cs)==2: cs=[random.random()<.7]
            if not cs: ok=False;break
            c=cs[0];l=left[c];l['n']-=1
            if l['big']: l['big'].pop()
            else: l['pawns']-=1
            b.set_piece_at(s,chess.Piece(R,c))
        if not ok: continue
        for s in ms:
            cs=[c for c in(True,False) if left[c]['n'] and (left[c]['small'] or left[c]['pawns'])]
            if not cs: ok=False;break
            c=random.choice(cs);l=left[c];l['n']-=1
            if l['pawns'] and (not l['small'] or random.random()<.6): l['pawns']-=1;p=P
            else: p=l['small'].pop(random.randrange(len(l['small'])))
            b.set_piece_at(s,chess.Piece(p,c))
        if not ok: continue
        for turn in(True,False):
            b.turn=turn
            if b.is_valid(): return b
    return None
res=collections.Counter();names=['XOR','AND','OR','MUX','CARRY','ZERO','SQUARE'];ex={}
for l in open('build/boards.txt'):
    k,r,m,g,c=map(int,l.split());r_,m_=bits(r),bits(m)
    if k==6: # promotion
        b=chess.Board(None);b.set_piece_at(chess.A1,chess.Piece(chess.KING,True));b.set_piece_at(chess.H8,chess.Piece(chess.KING,False))
        for s in r_: b.set_piece_at(s,chess.Piece(P,True))
        for s in m_: b.set_piece_at(s,chess.Piece(P,False))
        b.turn=bool(r_);good=b.is_valid()
        same=(not r_ and not m_ and c==0) or all(chess.Move((r_ or m_)[0],bits(c)[0],p) in b.legal_moves for p in(Q,R,B,N))
    else:
        b=dress(r_,m_,(44,60) if k<4 else (7,63));good=b is not None
        if good:
            if k<4: want=chess.BB_RANK_3;got=0
            else: want=(chess.BB_RANK_2|chess.BB_RANK_3|chess.BB_RANK_4)&~chess.BB_FILE_A;got=0
            for s in r_:
                a=int(b.attacks(s))
                if k>=4: a&=sum(1<<t for t in range(s+1,(s|7)+1))   # slides toward the h-file
                got|=a
            same=(got&want)==(c&want)
        else: same=False
    res[names[k],'legal' if good else 'ILLEGAL','agrees' if same else 'DIFFERS']+=1
    if good and len(r_)+len(m_)>len(ex.get(names[k],('',-1))[0:1]): ex[names[k]]=(b.fen(),)
for k,v in sorted(res.items()): print(*k,v)
for k,v in ex.items(): print(k,v[0])
