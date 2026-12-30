// Saves in chapters of both games and loads each one from the other. usage: saves.mjs wasm
import {boot} from './host.mjs';
const files=new Map(),e=await boot(process.argv[2],undefined,{},files);let t=0;const F2=0xbc,F3=0xbd;
const go=k=>{for(;k--;){t+=1000/35;e.tick(Math.ceil(t))}},tap=(...ks)=>{for(const k of ks){e.key(1,k,k<127?k:0);go(2);e.key(0,k,0);go(1)}};
const start=c=>{e.menu(1);go(2);tap(13);for(let i=0;i<7;i++)tap(('omedhru').charCodeAt(c-1));tap(13,13);go(5)};
const view=()=>Buffer.from(e.memory.buffer.slice(e.pixels(),e.pixels()+320*168)).toString('latin1');
const need=(a,b,w)=>{if(a!==b)throw Error(`${w}: ${a}, expected ${b}`)};
e.start();go(5);const at=[101,201,301,401,501,512,521],seen=[];
for(const c of [1,6,3,7,4,5]){start(c);need(e.where(),at[c-1],'chapter '+c);e.key(1,0xad,0);go(20+c);e.key(0,0xad,0);go(40);tap(F2);for(let i=0;i<6;i++)tap(49+seen.length);tap(13,97,98,13);go(5);seen.push(at[c-1])}
for(const n of [1,0,3,2,5,4,0,5]){tap(F3,49+n,13);go(6);need(e.where(),seen[n],'load '+n)}
console.log('saved and loaded',seen.join(' '),[...files].filter(f=>f[0].endsWith('.dsg')).map(f=>f[0].split('/').pop()+' '+f[1].length).join(', '));
