// Every arithmetic, logic and comparison instruction of the game is worked out here, on chess boards.
//
// A board is one 64-bit word, a1 = bit 0, h8 = bit 63. Input bits put men on squares. The only question ever asked is
// the one the rules of chess answer: which squares can a rook reach, sliding until the first man in its way?
// Two boards are played at once (one per half of a SIMD register). No add, subtract, multiply, compare, AND, OR or XOR
// instruction ever combines two values of the game; the bit operations below only set up men and slide rooks.
//
//   FILE BOARDS   eight gates, one per file, answer on the third rank. Kings stand on e6 and e8.
//     XOR   rook on rank 1 (a=1) or rank 5 (a=0), pawn on rank 2 (b=1) or rank 4 (b=0)
//     AND   rook on rank 1 if a=1, pawn on rank 2 if b=0
//     OR    rook on rank 1 if a=1, rook on rank 5 if b=1
//     MUX   rook on rank 1 if a=1, rook on rank 5 if b=1, pawn on rank 4 (s=1) or rank 2 (s=0)
//   RANK BOARDS   ranks 2, 3 and 4 each carry six bits on files b to g. Kings stand on h1 and h8.
//     CARRY rook where a carry is born, another man where it dies, nothing where it passes; a rook on the a-file is the
//           carry coming in. A square a rook reaches has a carry coming in, and the h-file is the carry going out.
//     ZERO  rook on the a-file, a man for every 1; the rook reaches the h-file only if there is none.
#include <wasm_simd128.h>
#include <stdint.h>
typedef uint32_t W; typedef uint64_t U; typedef v128_t V;
#define INL static inline __attribute__((always_inline))
#define CHESS(n) extern "C" __attribute__((export_name("cg_" #n),noinline))
#define OR_(a,b) wasm_v128_or(a,b)
#define AND_(a,b) wasm_v128_and(a,b)
#define ALL(x) wasm_i64x2_splat(x)
#ifdef TRACE
extern "C" __attribute__((import_module("env"),import_name("board"))) void board(int kind,U rooks,U men,U kings,U reach);
#define SHOW(kind,r,m,k,c) board(kind,wasm_u64x2_extract_lane(r,0),wasm_u64x2_extract_lane(m,0),k,wasm_u64x2_extract_lane(c,0)),board(kind,wasm_u64x2_extract_lane(r,1),wasm_u64x2_extract_lane(m,1),k,wasm_u64x2_extract_lane(c,1))
#else
#define SHOW(kind,r,m,k,c)
#endif

// ---- the rules: rooks slide along empty squares and stop at the first man, which they still reach
#ifdef TRACE // the whole slide, for checking against a chess program
INL V up(V r,V e){r=OR_(r,AND_(e,wasm_i64x2_shl(r,8)));e=AND_(e,wasm_i64x2_shl(e,8));r=OR_(r,AND_(e,wasm_i64x2_shl(r,16)));e=AND_(e,wasm_i64x2_shl(e,16));r=OR_(r,AND_(e,wasm_i64x2_shl(r,32)));return wasm_i64x2_shl(r,8);}
INL V down(V r,V e){r=OR_(r,AND_(e,wasm_u64x2_shr(r,8)));e=AND_(e,wasm_u64x2_shr(e,8));r=OR_(r,AND_(e,wasm_u64x2_shr(r,16)));e=AND_(e,wasm_u64x2_shr(e,16));r=OR_(r,AND_(e,wasm_u64x2_shr(r,32)));return wasm_u64x2_shr(r,8);}
#else        // the answer is read two squares away, so look no further than that
INL V up(V r,V e){return wasm_i64x2_shl(OR_(r,AND_(e,wasm_i64x2_shl(r,8))),8);}
INL V down(V r,V e){return wasm_u64x2_shr(OR_(r,AND_(e,wasm_u64x2_shr(r,8))),8);}
#endif
// a rook never steps from the h-file to the a-file of the next rank
const U NOT_A=~0x0101010101010101ull;
INL V right(V r,V e){e=AND_(e,ALL(NOT_A));r=OR_(r,AND_(e,wasm_i64x2_shl(r,1)));e=AND_(e,wasm_i64x2_shl(e,1));r=OR_(r,AND_(e,wasm_i64x2_shl(r,2)));e=AND_(e,wasm_i64x2_shl(e,2));r=OR_(r,AND_(e,wasm_i64x2_shl(r,4)));return AND_(wasm_i64x2_shl(r,1),ALL(NOT_A));}
const U FILE_KINGS=(1ull<<44)|(1ull<<60), RANK_KINGS=(1ull<<7)|(1ull<<63);
INL V files(int kind,V rooks,V men){V e=wasm_v128_not(OR_(OR_(rooks,men),ALL(FILE_KINGS)));
#ifndef TRACE
  if(kind==1)return up(rooks,e); // AND has rooks on the first rank only, none can come down to the third
#endif
  V c=OR_(up(rooks,e),down(rooks,e));SHOW(kind,rooks,men,FILE_KINGS,c);return c;}
INL V ranks(int kind,V rooks,V men){V e=wasm_v128_not(OR_(OR_(rooks,men),ALL(RANK_KINGS)));V c=right(rooks,e);SHOW(kind,rooks,men,RANK_KINGS,c);return c;}

// ---- wiring: byte k of a word is a rank of board k. "0" and "1" are the two places a man can stand.
struct Pair{V x,y;};
INL V both(W a){return wasm_u32x4_make(a,~a,0,0);} // bytes 0-3: the bit, bytes 4-7: its other place
INL V both2(W a,W b){return wasm_u32x4_make(a,~a,b,~b);}
// put byte (from+k) on rank i and byte (from2+k) on rank j, boards k = first, first+1
#define TWO(v,f,i,g,j,k) wasm_i8x16_shuffle(v,wasm_i64x2_const(0,0),R_(f,i,g,j,k,0),R_(f,i,g,j,k,1),R_(f,i,g,j,k,2),R_(f,i,g,j,k,3),R_(f,i,g,j,k,4),16,16,16,R_(f,i,g,j,(k)+1,0),R_(f,i,g,j,(k)+1,1),R_(f,i,g,j,(k)+1,2),R_(f,i,g,j,(k)+1,3),R_(f,i,g,j,(k)+1,4),16,16,16)
#define R_(f,i,g,j,k,n) ((n)==(i)?(f)+(k):(n)==(j)?(g)+(k):16)
INL W third(V x,V y){return wasm_u32x4_extract_lane(wasm_i8x16_shuffle(x,y,2,10,18,26,2,10,18,26,2,10,18,26,2,10,18,26),0);} // read the third ranks
INL W XOR(W a,W b){V v=both2(a,b);return third(files(0,TWO(v,0,0,4,4,0),TWO(v,8,1,12,3,0)),files(0,TWO(v,0,0,4,4,2),TWO(v,8,1,12,3,2)));}
INL W AND(W a,W b){V v=both2(a,b);return third(files(1,TWO(v,0,0,0,9,0),TWO(v,12,1,0,9,0)),files(1,TWO(v,0,0,0,9,2),TWO(v,12,1,0,9,2)));}
INL W OR(W a,W b){V v=both2(a,b),n=ALL(0);return third(files(2,TWO(v,0,0,8,4,0),n),files(2,TWO(v,0,0,8,4,2),n));}
INL W MUX(W s,W a,W b){V v=both2(a,b),t=both(s);return third(files(3,TWO(v,0,0,8,4,0),TWO(t,4,1,0,3,0)),files(3,TWO(v,0,0,8,4,2),TWO(t,4,1,0,3,2)));}

// six bits to each of ranks 2, 3, 4: bits 0-17 on the first board, 18-31 on the second
INL V lay(W x){V v=wasm_u64x2_make(x,x>>18);return OR_(OR_(wasm_i64x2_shl(AND_(v,ALL(0x3f)),9),wasm_i64x2_shl(AND_(v,ALL(0xfc0)),11)),wasm_i64x2_shl(AND_(v,ALL(0x3f000)),13));}
INL W lift(V v){V t=OR_(OR_(AND_(wasm_u64x2_shr(v,9),ALL(0x3f)),AND_(wasm_u64x2_shr(v,11),ALL(0xfc0))),AND_(wasm_u64x2_shr(v,13),ALL(0x3f000)));return (W)wasm_u64x2_extract_lane(t,0)|(W)wasm_u64x2_extract_lane(t,1)<<18;}
// the h-file of ranks 2-4 of both boards, laid along files b to g of one rank
INL W hfile(V c){W m=wasm_i8x16_bitmask(c);return (m&0x0e)|(m>>5&0x70);}
const U AFILE=0x01010100ull;
// carries into the six groups (files b-g) and out of the last (h): first try each group with and without a carry coming in
INL W groups(V born,V die,W cin){
  W with=hfile(ranks(4,OR_(born,ALL(AFILE)),die)), without=hfile(ranks(4,born,die));
  V c=ranks(4,wasm_u64x2_make((U)(without|cin)<<8,0),wasm_u64x2_make((U)(with^0x7e)<<8,0));
  return wasm_u32x4_extract_lane(c,0)>>8&0xff;}
INL W sum(W a,W b,W cin,W&cout){
  W p=XOR(a,b); V born=lay(AND(a,b)),die=lay(~OR(a,b));
  W g=groups(born,die,cin); cout=g>>7;
  V in=wasm_u64x2_make((U)(g>>1&1)<<8|(U)(g>>2&1)<<16|(U)(g>>3&1)<<24,(U)(g>>4&1)<<8|(U)(g>>5&1)<<16|(U)(g>>6&1)<<24);
  return XOR(p,lift(ranks(4,OR_(born,in),die)));}
INL W carry(W a,W b,W cin){return groups(lay(AND(a,b)),lay(~OR(a,b)),cin)>>7;} // the carry out of a+b+cin
INL W zero(W x){W m=hfile(ranks(5,ALL(AFILE),lay(x)));V c=ranks(5,wasm_u64x2_make(0x100,0),wasm_u64x2_make((U)(m^0x7e)<<8,0));return wasm_u32x4_extract_lane(c,0)>>15&1;}
INL W less(W a,W b){return carry(a,~b,1)^1;} // a-b borrows
#define TOP 0x80000000u                      // for signed numbers the sign bit's two squares change places
INL W flip(W a){return a^TOP;}
INL W spread(W bit){return 0u-(bit&1);}      // one signal wired to all eight files

// ---- instructions
CHESS(add) W cg_add(W a,W b){W c;return sum(a,b,0,c);}
CHESS(sub) W cg_sub(W a,W b){W c;return sum(a,~b,1,c);}
CHESS(and) W cg_and(W a,W b){return AND(a,b);}
CHESS(or) W cg_or(W a,W b){return OR(a,b);}
CHESS(xor) W cg_xor(W a,W b){return XOR(a,b);}
CHESS(eqz) W cg_eqz(W a){return zero(a);}
CHESS(nonzero) W cg_nonzero(W a){return zero(a)^1;}
CHESS(eq) W cg_eq(W a,W b){return zero(XOR(a,b));}
CHESS(ne) W cg_ne(W a,W b){return zero(XOR(a,b))^1;}
CHESS(ltu) W cg_ltu(W a,W b){return less(a,b);}
CHESS(gtu) W cg_gtu(W a,W b){return less(b,a);}
CHESS(leu) W cg_leu(W a,W b){return less(b,a)^1;}
CHESS(geu) W cg_geu(W a,W b){return less(a,b)^1;}
CHESS(lts) W cg_lts(W a,W b){return less(flip(a),flip(b));}
CHESS(gts) W cg_gts(W a,W b){return less(flip(b),flip(a));}
CHESS(les) W cg_les(W a,W b){return less(flip(b),flip(a))^1;}
CHESS(ges) W cg_ges(W a,W b){return less(flip(a),flip(b))^1;}
CHESS(select) W cg_select(W a,W b,W c){return MUX(spread(zero(c)),b,a);}
// a barrel shifter: five columns of MUX boards, the shifting itself is wiring
CHESS(shl) W cg_shl(W a,W n){a=MUX(spread(n),a<<1,a);a=MUX(spread(n>>1),a<<2,a);a=MUX(spread(n>>2),a<<4,a);a=MUX(spread(n>>3),a<<8,a);return MUX(spread(n>>4),a<<16,a);}
CHESS(shru) W cg_shru(W a,W n){a=MUX(spread(n),a>>1,a);a=MUX(spread(n>>1),a>>2,a);a=MUX(spread(n>>2),a>>4,a);a=MUX(spread(n>>3),a>>8,a);return MUX(spread(n>>4),a>>16,a);}
CHESS(shrs) W cg_shrs(W x,W n){int a=x;a=MUX(spread(n),a>>1,a);a=MUX(spread(n>>1),a>>2,a);a=MUX(spread(n>>2),a>>4,a);a=MUX(spread(n>>3),a>>8,a);return MUX(spread(n>>4),a>>16,a);}
#define ROL(a,k) ((a)<<(k)|(a)>>(32-(k)))
CHESS(rotl) W cg_rotl(W a,W n){a=MUX(spread(n),ROL(a,1),a);a=MUX(spread(n>>1),ROL(a,2),a);a=MUX(spread(n>>2),ROL(a,4),a);a=MUX(spread(n>>3),ROL(a,8),a);return MUX(spread(n>>4),ROL(a,16),a);}
CHESS(rotr) W cg_rotr(W a,W n){a=MUX(spread(n),ROL(a,31),a);a=MUX(spread(n>>1),ROL(a,30),a);a=MUX(spread(n>>2),ROL(a,28),a);a=MUX(spread(n>>3),ROL(a,24),a);return MUX(spread(n>>4),ROL(a,16),a);}
CHESS(clz) W cg_clz(W a){W n=0,z=zero(a),t;t=zero(a>>16);n|=t<<4;a=MUX(spread(t),a<<16,a);t=zero(a>>24);n|=t<<3;a=MUX(spread(t),a<<8,a);t=zero(a>>28);n|=t<<2;a=MUX(spread(t),a<<4,a);t=zero(a>>30);n|=t<<1;a=MUX(spread(t),a<<2,a);n|=zero(a>>31);return MUX(spread(z),32,n);}
CHESS(ctz) W cg_ctz(W a){W n=0,z=zero(a),t;t=zero(a<<16);n|=t<<4;a=MUX(spread(t),a>>16,a);t=zero(a<<24);n|=t<<3;a=MUX(spread(t),a>>8,a);t=zero(a<<28);n|=t<<2;a=MUX(spread(t),a>>4,a);t=zero(a<<30);n|=t<<1;a=MUX(spread(t),a>>2,a);n|=zero(a<<31);return MUX(spread(z),32,n);}
CHESS(popcnt) W cg_popcnt(W a){W n=0,c;for(int i=0;i<32;i++)n=sum(n,a>>i&1,0,c);return n;}
// long multiplication: one row for each 1 in b, kept as a sum and a set of carries until the last row
struct Save{W s,c;};
INL void row(Save&t,W x){W p=XOR(t.s,x),m=MUX(p,t.c,x);t.s=XOR(p,t.c);t.c=m;} // carries come out one place too low
INL W negate(W a,W s){W c;return sum(XOR(a,spread(s)),0,s&1,c);} // -a if s
INL W times(W a,W b){Save t={0,0};for(;b;b>>=1,a<<=1)if(b&1){t.c<<=1;row(t,a);}W c;return sum(t.s,t.c<<1,0,c);}
// a small negative number is nearly all 1s: turn both signs round, the product stays the same and has fewer rows
CHESS(mul) W cg_mul(W a,W b){if(b>>31){a=negate(a,1);b=negate(b,1);}return times(a,b);}
CHESS(fixedmul) W cg_fixedmul(W a,W b){ // (a*b)>>16, signed, on bits 0 to 47
  W xl=a,xh=spread(a>>31),c;
  if(b>>31){xl=sum(~xl,0,1,c);xh=sum(~xh,0,c,c);b=negate(b,1);}
  U x=(U)xl|(U)xh<<32; W sl=0,sh=0,cl=0,ch=0;
  for(;b;b>>=1,x<<=1)if(b&1){W l=(W)x,h=(W)(x>>32);
    W al=cl<<1,ah=ch<<1|cl>>31; W p=XOR(sl,l),q=XOR(sh,h);cl=MUX(p,al,l);ch=MUX(q,ah,h);sl=XOR(p,al);sh=XOR(q,ah);}
  W lo=sum(sl,cl<<1,0,c),hi=sum(sh,ch<<1|cl>>31,c,c);return hi<<16|lo>>16;}
// long division, one bit of the answer at a time: take the divisor away, keep the result if it did not go below nothing
INL void digit(W&r,W&q,W d,W bit){W top=r>>31,c;r=r<<1|bit;W t=sum(r,~d,1,c);W ok=OR(c,top);r=MUX(spread(ok),t,r);q=q<<1|(ok&1);}
INL W divide(W a,W d,W&r){W c,q=0,n=sum(cg_clz(d),~cg_clz(a),1,c); // the answer has n+1 digits; the ones before are 0
  if(n>>5){r=a;return 0;}
  r=n==31?0:a>>(n+1);for(int i=n;i>=0;i--)digit(r,q,d,a>>i&1);return q;}
CHESS(divu) W cg_divu(W a,W d){W r;return divide(a,d,r);}
CHESS(remu) W cg_remu(W a,W d){W r;divide(a,d,r);return r;}
CHESS(divs) W cg_divs(W a,W d){W s=XOR(a,d)>>31;return negate(cg_divu(negate(a,a>>31),negate(d,d>>31)),s);}
CHESS(rems) W cg_rems(W a,W d){return negate(cg_remu(negate(a,a>>31),negate(d,d>>31)),a>>31);}
CHESS(fixeddiv) W cg_fixeddiv(W a,W d){W s=XOR(a,d)>>31;a=negate(a,a>>31);d=negate(d,d>>31);W r=a>>14,q=0;for(int i=13;i>=-16;i--)digit(r,q,d,i<0?0:a>>i&1);return negate(q,s);}
// ---- 64-bit instructions, two words at a time
#define LO(a) ((W)(a))
#define HI(a) ((W)((a)>>32))
#define JOIN(l,h) ((U)(l)|(U)(h)<<32)
INL U sum64(U a,U b,W c){W l=sum(LO(a),LO(b),c,c),h=sum(HI(a),HI(b),c,c);return JOIN(l,h);}
INL W less64(U a,U b){W c=carry(LO(a),~LO(b),1);return carry(HI(a),~HI(b),c)^1;}
#define TOP64 0x8000000000000000ull
INL U MUX64(W s,U a,U b){return JOIN(MUX(s,LO(a),LO(b)),MUX(s,HI(a),HI(b)));}
CHESS(add64) U cg_add64(U a,U b){return sum64(a,b,0);}
CHESS(sub64) U cg_sub64(U a,U b){return sum64(a,~b,1);}
CHESS(and64) U cg_and64(U a,U b){return JOIN(AND(LO(a),LO(b)),AND(HI(a),HI(b)));}
CHESS(or64) U cg_or64(U a,U b){return JOIN(OR(LO(a),LO(b)),OR(HI(a),HI(b)));}
CHESS(xor64) U cg_xor64(U a,U b){return JOIN(XOR(LO(a),LO(b)),XOR(HI(a),HI(b)));}
CHESS(eqz64) W cg_eqz64(U a){return zero(OR(LO(a),HI(a)));}
CHESS(eq64) W cg_eq64(U a,U b){return zero(OR(XOR(LO(a),LO(b)),XOR(HI(a),HI(b))));}
CHESS(ne64) W cg_ne64(U a,U b){return zero(OR(XOR(LO(a),LO(b)),XOR(HI(a),HI(b))))^1;}
CHESS(ltu64) W cg_ltu64(U a,U b){return less64(a,b);}
CHESS(gtu64) W cg_gtu64(U a,U b){return less64(b,a);}
CHESS(leu64) W cg_leu64(U a,U b){return less64(b,a)^1;}
CHESS(geu64) W cg_geu64(U a,U b){return less64(a,b)^1;}
CHESS(lts64) W cg_lts64(U a,U b){return less64(a^TOP64,b^TOP64);}
CHESS(gts64) W cg_gts64(U a,U b){return less64(b^TOP64,a^TOP64);}
CHESS(les64) W cg_les64(U a,U b){return less64(b^TOP64,a^TOP64)^1;}
CHESS(ges64) W cg_ges64(U a,U b){return less64(a^TOP64,b^TOP64)^1;}
CHESS(select64) U cg_select64(U a,U b,W c){return MUX64(spread(zero(c)),b,a);}
CHESS(shl64) U cg_shl64(U a,U n){for(int i=0;i<6;i++)a=MUX64(spread(LO(n)>>i),a<<(1<<i),a);return a;}
CHESS(shru64) U cg_shru64(U a,U n){for(int i=0;i<6;i++)a=MUX64(spread(LO(n)>>i),a>>(1<<i),a);return a;}
CHESS(shrs64) U cg_shrs64(U a,U n){for(int i=0;i<6;i++)a=MUX64(spread(LO(n)>>i),(U)((long long)a>>(1<<i)),a);return a;}
CHESS(mul64) U cg_mul64(U a,U b){U t=0;for(;b;b>>=1,a<<=1)if(b&1)t=sum64(t,a,0);return t;}
INL U divide64(U a,U d,U&r){U q=0;r=0;for(int i=63;i>=0;i--){W top=HI(r)>>31;r=r<<1|(a>>i&1);W c,l=sum(LO(r),~LO(d),1,c),h=sum(HI(r),~HI(d),c,c);W ok=OR(c,top);r=MUX64(spread(ok),JOIN(l,h),r);q=q<<1|(ok&1);}return q;}
CHESS(divu64) U cg_divu64(U a,U d){U r;return divide64(a,d,r);}
CHESS(remu64) U cg_remu64(U a,U d){U r;divide64(a,d,r);return r;}
INL U negate64(U a,W s){return sum64(cg_xor64(a,JOIN(spread(s),spread(s))),0,s&1);}
CHESS(divs64) U cg_divs64(U a,U d){return negate64(cg_divu64(negate64(a,HI(a)>>31),negate64(d,HI(d)>>31)),XOR(HI(a),HI(d))>>31);}
CHESS(rems64) U cg_rems64(U a,U d){return negate64(cg_remu64(negate64(a,HI(a)>>31),negate64(d,HI(d)>>31)),HI(a)>>31);}
CHESS(clz64) U cg_clz64(U a){W z=zero(HI(a)),c;return sum(MUX(spread(z),32,0),cg_clz(MUX(spread(z),LO(a),HI(a))),0,c);}
CHESS(ctz64) U cg_ctz64(U a){W z=zero(LO(a)),c;return sum(MUX(spread(z),32,0),cg_ctz(MUX(spread(z),HI(a),LO(a))),0,c);}
// ---- walls and floors. The tables lie on addresses that end in zeros, so a table and an entry are joined by wiring; what
// is left to work out for each square is one step along the texture.
#define PICK(table,i) (*(const uint8_t*)((W)(table)|(W)(i)))
static uint8_t strip[128] __attribute__((aligned(128)));
CHESS(column) void cg_column(uint8_t*d,W n,W at,W step,const uint8_t*src,const uint8_t*light){W c; // n squares downwards
  for(int i=0;i<128;i+=16)wasm_v128_store(strip+i,wasm_v128_load(src+i));
#define DOT(k) d[k*320]=PICK(light,PICK(strip,at>>16&127));at=sum(at,step,0,c);
  for(W m=n>>3;!zero(m);m=sum(m,~0u,0,c)){DOT(0)DOT(1)DOT(2)DOT(3)DOT(4)DOT(5)DOT(6)DOT(7)d=(uint8_t*)sum((W)d,8*320,0,c);}
  if(n&4){DOT(0)DOT(1)DOT(2)DOT(3)d=(uint8_t*)sum((W)d,4*320,0,c);}
  if(n&2){DOT(0)DOT(1)d=(uint8_t*)sum((W)d,2*320,0,c);}
  if(n&1)d[0]=PICK(light,PICK(strip,at>>16&127));
#undef DOT
}
CHESS(span) void cg_span(uint8_t*d,W n,W at,W step,const uint8_t*flat,const uint8_t*light){W c; // n squares to the right
#define DOT(k) d[k]=PICK(light,PICK(flat,at>>26|(at>>4&0xfc0)));at=sum(at,step,0,c);
  for(W m=n>>3;!zero(m);m=sum(m,~0u,0,c)){DOT(0)DOT(1)DOT(2)DOT(3)DOT(4)DOT(5)DOT(6)DOT(7)d=(uint8_t*)sum((W)d,8,0,c);}
  if(n&4){DOT(0)DOT(1)DOT(2)DOT(3)d=(uint8_t*)sum((W)d,4,0,c);}
  if(n&2){DOT(0)DOT(1)d=(uint8_t*)sum((W)d,2,0,c);}
  if(n&1)d[0]=PICK(light,PICK(flat,at>>26|(at>>4&0xfc0)));
#undef DOT
}
// ---- the picture: every square of the wall is the promotion square of its own game
// White pawn on the 7th or Black pawn on the 2nd, kings on a1 and h8. The number says who is to move and what the pawn
// becomes: 0-2 Black promotes to queen, rook, knight; 3 Black has no pawn and the square stays empty; 4-7 White promotes
// to bishop, knight, rook, queen. White uses d8 (dark) or e8 (light), Black e1 (dark) or d1 (light), whichever matches.
#include "paint.h"
CHESS(square) int cg_square2(U n0,U n1,U light0,U light1){
  V n=wasm_u64x2_make(n0,n1),light=wasm_i64x2_neg(wasm_u64x2_make(light0,light1)),one=ALL(1);
  V white=wasm_i64x2_neg(AND_(wasm_u64x2_shr(n,2),one)),pick=AND_(n,ALL(3)),none=wasm_i64x2_eq(n,ALL(3));
  V wp=AND_(white,wasm_v128_bitselect(ALL(1ull<<52),ALL(1ull<<51),light));
  V bp=wasm_v128_andnot(wasm_v128_andnot(wasm_v128_bitselect(ALL(1ull<<11),ALL(1ull<<12),light),white),none);
  V free=wasm_v128_not(OR_(OR_(wp,bp),ALL(1|1ull<<63)));
  V w8=AND_(wasm_i64x2_shl(wp,8),free),b1=AND_(wasm_u64x2_shr(bp,8),free);                     // the pawn moves
  V w=wasm_i64x2_ne(w8,ALL(0)),b=wasm_i64x2_ne(b1,ALL(0));                                      // what stands there now
  V r=OR_(OR_(AND_(w,OR_(pick,ALL(4))),AND_(b,pick)),wasm_v128_andnot(ALL(3),OR_(w,b)));
  SHOW(6,wp,bp,1|1ull<<63,OR_(w8,b1));
  return wasm_u32x4_extract_lane(r,0)|wasm_u32x4_extract_lane(r,2)<<8;}
CHESS(wall) uint8_t*cg_wall(const uint8_t*px,int palette){static uint8_t out[320*200];const uint8_t*box=paint[palette]; // which box of men, which man
  for(int y=0;y<200;y++)for(int x=0;x<320;x+=2){int i=y*320+x;uint8_t a=box[px[i]],b=box[px[i+1]];int m=cg_square2(a&7,b&7,y&1^1,y&1);out[i]=(a&0xf8)|(m&0xff);out[i+1]=(b&0xf8)|(m>>8);}
  return out;}
