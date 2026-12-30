import {boot} from './host.mjs';import fs from 'fs';
const e=await boot('build/engine.wasm');e.start();let t=0,o=[];const K=[0xad,0xac,0xae,0xa3,0xa2];
for(let i=0;i<1500;i++){t+=1000/35;if(i%25==0){for(const k of K)e.key(0,k);const j=(i/25)%7;e.key(1,[0xad,0xac,0xad,0xa2,0xad,0xae,0xa3][j]);if(j==3)e.key(1,0xad)}e.tick(Math.ceil(t));if(i%25==20)o.push(Buffer.from(new Uint8Array(e.memory.buffer,e.pixels(),64000)))}
fs.writeFileSync('build/frames.bin',Buffer.concat(o))
