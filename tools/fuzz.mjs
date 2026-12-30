// random play and random menus on any of the 68 levels; any error the engine raises is printed. usage: fuzz.mjs wasm seed0 seeds tics
import {boot} from './host.mjs';
const [,,file,s0,ns,tics]=process.argv;const seen={};let runs=0;
const PLAY=[0xad,0xad,0xad,0xaf,0xac,0xae,0xa0,0xa1,0xa3,0xa2,0xa2,0xb6,49,50,51,52,53,54,55,9],MENU=[27,27,13,13,0xad,0xaf,0xaf,0xac,0xae,121,110,9];
for(let s=+s0;s<+s0+ +ns;s++){let x=s*2654435761>>>0||1;const r=n=>{x^=x<<13;x>>>=0;x^=x>>>17;x^=x<<5;x>>>=0;return x%n};
 const e=await boot(file);let t=0,i=0,log=[],quiet=true;
 try{e.start();const go=n=>{for(let k=0;k<n;k++,i++){t+=1000/35*(1+r(3));if(!quiet&&s%4<2&&r(3)==0)e.mouse(r(400)-200,r(300)-150);if(!quiet&&r(200)==0)e.menu(r(2));e.tick(Math.ceil(t));e.cg_wall?.(e.pixels(),e.palette())}};const tap=k=>{log.push(k);e.key(1,k,k<127?k:0);go(1+r(3));e.key(0,k);go(1)};
  go(5);const n=(s*29)%68,ep=n<36?(n/9|0)+1:5;e.menu(1);go(2);for(const k of [13,'omedh'.charCodeAt(ep-1),13,13])tap(k);go(3);
  for(const c of 'idclev'+(ep<5?''+ep+(n%9+1):String(n-35).padStart(2,'0')))tap(c.charCodeAt(0));go(5);if(e.where()!==ep*100+(ep<5?n%9+1:n-35))throw Error('is at '+e.where());if(s%3)for(const c of 'iddqdidkfa')tap(c.charCodeAt(0));
  quiet=false;const menus=s%2;const down=new Set();
  while(i<+tics){if(menus&&r(3)==0)tap(MENU[r(MENU.length)]);else{const k=PLAY[r(PLAY.length)];log.push(k);if(down.has(k)){down.delete(k);e.key(0,k)}else{down.add(k);e.key(1,k,k<127?k:0)}go(1+r(12))}}
 }catch(err){const k=(err.stack||'').split('\n').slice(0,7).map(l=>l.replace(/\(wasm.*|file:.*/,'').trim()).join(' < ');(seen[k]??=[]).push([s,i,log.slice(-8).join(',')])}runs++}
console.log(runs,'runs',Object.keys(seen).length,'kinds of error');for(const k in seen)console.log(seen[k].length,'x',k,'\n   e.g. seed/tic/keys',seen[k][0].join(' '));
