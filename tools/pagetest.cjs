// saves, reloads the page, loads, ends the game and starts again in a real browser. needs playwright
const {chromium,devices}=require('playwright');const U='file://'+require('path').resolve(__dirname,'../index.html');
(async()=>{const b=await chromium.launch({args:['--use-gl=swiftshader','--enable-unsafe-swiftshader']});const errors=[];
const watch=p=>{p.on('pageerror',e=>errors.push(e.message));p.on('console',m=>{if(m.type()=='error')errors.push(m.text())});p.on('worker',w=>w.on('console',m=>{if(m.type()=='error')errors.push('worker '+m.text())}))};
const c=await b.newContext({viewport:{width:1300,height:850}});await c.addInitScript(()=>{window.n_=0;const W=Worker;window.Worker=class extends W{constructor(u){super(u);this.addEventListener('message',e=>{if(!e.data.name)n_++})}}});
let p=await c.newPage();watch(p);await p.goto(U);const ready=()=>p.waitForFunction(()=>n_>10,null,{timeout:30000});await ready();
const k=async(x,ms=120)=>{await p.keyboard.down(x);await p.waitForTimeout(ms);await p.keyboard.up(x);await p.waitForTimeout(200)};
await k('w',1500);await k('Space',400);
await k('Escape');for(let i=0;i<3;i++)await k('ArrowDown');await k('Enter');await k('Enter');for(const x of 'we saved')await k(x==' '?'Space':x,70);await p.screenshot({path:__dirname+'/../build/p1.png'});await k('Enter');await p.waitForTimeout(700);await p.screenshot({path:__dirname+'/../build/p2.png'});
console.log('stored',await p.evaluate(()=>Object.keys(localStorage).map(k=>k+':'+localStorage[k].length).join()));
await p.reload();await ready();await k('Escape');for(let i=0;i<2;i++)await k('ArrowDown');await k('Enter');await p.waitForTimeout(300);await p.screenshot({path:__dirname+'/../build/p3.png'});await k('Enter');await p.waitForTimeout(900);await p.screenshot({path:__dirname+'/../build/p4.png'});
await k('Escape');await k('ArrowUp');await k('ArrowUp');await k('ArrowUp');for(let i=0;i<5;i++)await k('ArrowDown');await k('Enter');await k('y');await p.waitForTimeout(900);await p.screenshot({path:__dirname+'/../build/p5.png'});
await k('Escape');await k('Enter');await k('Enter');await p.waitForTimeout(1500);await p.screenshot({path:__dirname+'/../build/p6.png'});
console.log('errors',errors.length,errors.slice(0,5));await b.close()})()
