// The same play on both builds: ordinary arithmetic and chess arithmetic must draw the same pictures. Every level, looking up, down and around. usage: compare.mjs part parts
import {boot} from './host.mjs';
const [,,part,parts]=process.argv;let bad=0,all=0;const at=[];
for(let n=+part;n<68;n+=+parts){
 const A=await boot('build/engine.wasm'),C=await boot('build/chess.wasm');let t=0,worse=0;A.start();C.start();const both=f=>{f(A);f(C)},ep=n<36?(n/9|0)+1:5,map=ep<5?n%9+1:n-35;
 const go=(k,m)=>{for(;k--;){t+=1000/35;both(e=>{if(m)e.mouse(...m);e.tick(Math.ceil(t))});all++;if(Buffer.from(A.memory.buffer,A.pixels(),64000).compare(Buffer.from(C.memory.buffer,C.pixels(),64000)))worse++}};
 const tap=(...ks)=>{for(const k of ks){both(e=>e.key(1,k,k<127?k:0));go(2);both(e=>e.key(0,k,0));go(1)}};
 go(2);both(e=>e.menu(1));go(1);tap(13,'omedh'.charCodeAt(ep-1),13,13);tap(...[...'idclev'+(ep<5?''+ep+map:String(map).padStart(2,'0'))].map(c=>c.charCodeAt(0)));go(3);
 if(A.where()!==ep*100+map||C.where()!==A.where())throw Error('at '+A.where()+' and '+C.where());
 both(e=>e.key(1,0xad,0));go(12,[60,30]);tap(0xa3);go(12,[-90,-40]);both(e=>e.key(0,0xad,0));go(6,[200,0]);
 bad+=worse;if(worse)at.push(ep*100+map+':'+worse);
}
console.log('part',part,'differing',bad,'of',all,'frames',at.join(' '));
