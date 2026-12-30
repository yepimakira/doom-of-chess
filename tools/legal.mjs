// writes out boards from random instructions, a few hundred of each kind
import fs from 'fs';const n=[0,0,0,0,0,0,0],o=[];let skip=0;
const env={board(k,r,m,g,c){if(n[k]<400&&(++skip%3==0||k==6)){n[k]++;o.push([k,r,m,g,c].map(x=>BigInt.asUintN(64,BigInt(x)).toString()).join(' '))}}};
const e=(await WebAssembly.instantiate(fs.readFileSync('build/trace.wasm'),{env})).instance.exports;
const r=()=>Math.random()<.15?[0,-1,0x55555555,1][Math.random()*4|0]:Math.random()*2**32|0;
for(let i=0;i<300;i++){e.cg_xor(r(),r());e.cg_and(r(),r());e.cg_or(r(),r());e.cg_add(r(),r());e.cg_select(r(),r(),r()&1);e.cg_eqz(r()&r()&r());for(let k=0;k<8;k++)e.cg_square(BigInt(k),BigInt(7-k),BigInt(i&1),BigInt(i>>1&1))}
fs.writeFileSync('build/boards.txt',o.join('\n'));console.log(n.join(' '))
