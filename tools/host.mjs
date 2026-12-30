import fs from 'fs';
const disk=new Function(fs.readFileSync(new URL('../src/files.js',import.meta.url),'utf8')+';return disk')();
export async function boot(file,wadf='build/game.wad',extra={},files=new Map()){
 const mod=await WebAssembly.compile(fs.readFileSync(file));let inst;const dv=()=>new DataView(inst.exports.memory.buffer);
 const w=disk(files,()=>inst.exports.memory,()=>{});const say=w.fd_write;const calls=new Proxy(w,{get:(o,k)=>k=='fd_write'?(fd,io,n,out)=>{if((process.env.V||fd==2)&&fd<3){for(let i=0;i<n;i++)process.stderr.write(Buffer.from(inst.exports.memory.buffer,dv().getUint32(io+8*i,true),dv().getUint32(io+8*i+4,true)))}return say(fd,io,n,out)}:o[k]});
 const imp={wasi_snapshot_preview1:calls,...extra};
 inst=await WebAssembly.instantiate(mod,imp);inst.exports._initialize?.();
 if(wadf){const d=fs.readFileSync(wadf);const p=inst.exports.wad(d.length);new Uint8Array(inst.exports.memory.buffer).set(d,p);}
 return inst.exports}
export function ppm(e,out,s=2){const w=fs.readFileSync('build/game.wad');const n=w.readInt32LE(4),o=w.readInt32LE(8);let pal;for(let i=0;i<n;i++)if(w.toString('latin1',o+16*i+8,o+16*i+15)=='PLAYPAL')pal=w.readInt32LE(o+16*i)+768*e.palette();
 const p=new Uint8Array(e.memory.buffer,e.pixels(),320*200);const b=Buffer.alloc(320*200*3*s*s);for(let y=0;y<200*s;y++)for(let x=0;x<320*s;x++){const c=p[((y/s|0)*320)+(x/s|0)];w.copy(b,(y*320*s+x)*3,pal+c*3,pal+c*3+3)}
 fs.writeFileSync(out,Buffer.concat([Buffer.from(`P6 ${320*s} ${200*s} 255\n`),b]))}
