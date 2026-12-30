// Plays the levels of a chapter in order by leaving each one, through the counting screen, the map and the story pages. usage: story.mjs wasm chapter [pictures]
import {boot,ppm} from './host.mjs';
const [,,file,ch,pics]=process.argv,ep=+ch,e=await boot(file);let t=0,shot=0;const seen=[];
const go=k=>{for(;k--;){t+=1000/35;e.tick(Math.ceil(t))}},pic=n=>{if(pics)ppm(e,`${pics}/s${ch}_${String(shot++).padStart(2,'0')}_${n}.ppm`,1)};
const tap=(...ks)=>{for(const k of ks){e.key(1,k,k<127?k:0);go(2);e.key(0,k,0);go(1)}};
const state=()=>e.screen();
const need=(a,b,w)=>{if(a!==b)throw Error(`${w}: ${a}, expected ${b}`)};
e.start();go(3);e.menu(1);go(2);tap(13);for(let i=1;i<ep;i++)tap(0xaf);go(40);pic('chapters');tap(13);go(40);tap(13);go(40);
need(e.where(),ep<5?ep*100+1:500+[1,12,21][ep-5],'start');
const leave=secret=>{e.leave(secret?1:0);go(4)};
const next=(secret,want,story)=>{const from=e.where();leave(secret);need(state(),1,'counting screen');go(30);tap(0xa2);go(20);if(!shot||from%7==0)pic('count'+from);tap(0xa2);go(30);if(from%7==0)pic('next'+from);tap(0xa2);go(20);
 if(story){need(state(),2,'story');for(let i=0;i<40;i++){go(50);if(i%8==7)pic('story'+from)}tap(0xa3);go(20)}
 for(let i=0;i<20&&state()!==0;i++)go(10);need(state(),0,'next level after '+from);need(e.where(),want,'after '+from);go(30);seen.push(want)};
if(ep<5){const at={1:3,2:5,3:6,4:2}[ep];
 for(let m=1;m<8;m++){if(m===at){next(true,ep*100+9);next(false,ep*100+at+1)}else next(false,ep*100+m+1)}
 leave(false);need(state(),2,'ending');for(let i=0;i<60;i++){go(50);if(i%6==5)pic('ending')}}
else{const last={5:11,6:20,7:30}[ep];
 for(let m=[1,12,21][ep-5];m<=last;m++){if(m===30)break;const s=[6,11,20].includes(m);if(m===15){next(true,531,true);next(true,532,true);next(false,516)}else next(false,501+m,s)}
 if(ep===7){leave(false);go(30);tap(0xa2);go(20);tap(0xa2);go(30);tap(0xa2);go(20);need(state(),2,'last story');go(700);tap(0xa3);go(30);for(let i=0;i<36;i++){tap(0xa3);go(60);if(i%6==0)pic('cast')}}}
console.log('chapter',ch,'levels',seen.join(' '));
