const fs=require('node:fs'),assert=require('node:assert/strict');
const {exports:{supercell,carry,nit}}=new WebAssembly.Instance(new WebAssembly.Module(Buffer.from(fs.readFileSync(__dirname+'/timd.hex','utf8').trim(),'hex')));
const U=x=>BigInt.asUintN(64,x), M=(1n<<64n)-1n;
let count=0,seed=123456789n;
function rnd(){seed=U(seed^(seed<<13n));seed=U(seed^(seed>>7n));seed=U(seed^(seed<<17n));return seed}
function check(a,b){assert.deepEqual(a,b);count++}
const c=(a,b)=>carry(...a,...b).map(U), id=[0n,M];
for(let k=0;k<1024;k++){
 const a=[rnd(),rnd()],b=[rnd(),rnd()],d=[rnd(),rnd()],e=[rnd(),rnd()];
 check(c(c(c(a,b),d),e),c(c(a,b),c(d,e)));check(c(c(a,b),c(d,e)),c(a,c(b,c(d,e))));check(c(id,a),a);check(c(a,id),a);
 const x=rnd(),y=rnd(),z=rnd(),f=rnd(),q=rnd(),p=rnd();
 for(const pulse of [0,1,2]){const [next,event]=supercell(x,y,z,f,q,p,pulse).map(U);let expected=0n;for(let bit=0n;bit<64n;bit++){const m=1n<<bit;if(pulse===1&&((x^y)&m)&&(z&m)&&(f&m)&&(q&m)&&(p&m))expected|=m}check(event,expected);check(next,x^expected);check(next^event,x);check(event&U(~(z&f&q&p)),0n)}
}
const kore=BigUint64Array.from({length:64},rnd),initial=kore.slice();
for(let i=0;i<4;i++)check(kore.subarray(i*16,(i+1)*16).buffer,kore.buffer);
for(let i=0;i<2;i++)check(kore.subarray(i*32,(i+1)*32).buffer,kore.buffer);
check(kore,initial);
for(let i=0;i<64;i++){let [n,e]=supercell(kore[i],~kore[i],M,M,M,M,1).map(U);let [n2,e2]=supercell(n,kore[i],M,M,M,M,1).map(U);check(n2,kore[i]);check(nit(...nit(0n,0n,e),e2).map(U),[0n,M]);check(supercell(kore[i],0n,0n,M,M,M,1).map(U),[kore[i],0n]);}
console.log(JSON.stringify({assertions:count,scope:'scalar WATM fixture, 64 lanes per 4096-bit Kore; no optics or native execution'},null,2));
