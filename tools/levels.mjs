// Starts every level the way a player would, looks around and plays it at random. usage: levels.mjs wasm part parts tics
import fs from 'fs';import {boot,ppm} from './host.mjs';
const [,,file,part,parts,tics,pics]=process.argv,all=[];
for(let e=1;e<5;e++)for(let m=1;m<10;m++)all.push([e,m]);for(let m=1;m<33;m++)all.push([5,m]);
const code=s=>[...s].map(c=>c.charCodeAt(0));let bad=0;const slow=[];
for(let n=+part;n<all.length;n+=+parts){
 const [ep,map]=all[n],name=ep<5?`E${ep}M${map}`:`MAP${String(map).padStart(2,'0')}`;let x=(n+1)*2654435761>>>0;const r=k=>{x^=x<<13;x>>>=0;x^=x>>>17;x^=x<<5;x>>>=0;return x%k};
 const e=await boot(file);let t=0,took=[];const go=(k,f=1)=>{for(;k--;){t+=1000/35;const a=performance.now();e.tick(Math.ceil(t));if(f)took.push(performance.now()-a)}};
 const tap=(...ks)=>{for(const k of ks){e.key(1,k,k<127?k:0);go(2,0);e.key(0,k,0);go(1,0)}};
 try{
  e.start();go(3,0);e.menu(1);go(2,0);tap(13);for(let i=1;i<ep;i++)tap(0xaf);tap(13,13);go(3,0);
  tap(...code('idclev'+(ep<5?''+ep+map:String(map).padStart(2,'0'))));go(4,0);
  if(e.where()!==ep*100+map)throw Error('is at '+e.where());
  took=[];go(8);if(pics)ppm(e,`${pics}/${name}.ppm`,1);
  tap(...code('iddqdidkfa'));const down=new Set(),keys=[0xad,0xad,0xaf,0xac,0xae,0xa0,0xa1,0xa3,0xa3,0xa2,0xb6,49,50,51,52,53,54,55];
  for(let i=0;i<+tics;){const k=keys[r(keys.length)];if(down.has(k)){down.delete(k);e.key(0,k,0)}else{down.add(k);e.key(1,k,k<127?k:0)}const d=2+r(8);if(r(2))e.mouse(r(300)-150,r(100)-50);go(d);i+=d}
  for(const k of down)e.key(0,k,0);go(2,0);
 }catch(x){bad++;console.log(name,x.message,(x.stack||'').split('\n').slice(1,6).map(l=>l.replace(/\(wasm.*|file:.*/,'').trim()).join(' < '))}
 took.sort((a,b)=>a-b);slow.push([name,took[took.length>>1]?.toFixed(1),took[took.length*.95|0]?.toFixed(1),(took.at(-1)||0).toFixed(0)].join(' '));
}
console.log('part',part,'errors',bad,'| level, median ms, p95, max:',slow.join(', '));
