const run = ()=>{
let count=0;const ck=x=>{if(!x)throw Error("check "+count);count++};const near=(a,b)=>Math.abs(a-b)<=1e-12*Math.max(1,Math.abs(a),Math.abs(b));
function read(s,t,tau){if(![s.a,s.t,t,tau].every(Number.isFinite)||s.a<0||s.a>1||t<s.t||tau<=0)throw Error("domain");return s.a*Math.exp(-(t-s.t)/tau)}
function step(s,t,tau,u,admitted){const v=read(s,t,tau);if(!admitted)return s;if(!Number.isFinite(u)||u<=0||u>1)throw Error("impulse");return {a:Math.min(1,v+u),t}}
function settle(x,target,q,eps,max){if(![x,target,q,eps].every(Number.isFinite)||q<0||q>=1||eps<=0||!Number.isInteger(max)||max<1||max>8)throw Error("domain");let steps=0;while(Math.abs(x-target)>eps&&steps<max){x=target+q*(x-target);steps++}return {x,steps,stable:Math.abs(x-target)<=eps}}
function reject(fn){let ok=false;try{fn()}catch{ok=true}ck(ok)}
for(const tau of [.25,.35,.5,1])for(const a of [0,.1,.5,1])for(const dt of [0,.001,.05,.1,.35,1,1000]){const s=Object.freeze({a,t:0});const v=read(s,dt,tau);ck(v>=0&&v<=a);ck(near(read(s,dt,tau),v));ck(near(read({a:read(s,dt/2,tau),t:dt/2},dt,tau),v));ck(step(s,dt,tau,.9,false)===s);for(const u of [.01,.3,1]){const n=step(s,dt,tau,u,true);ck(near(n.a,Math.min(1,v+u)));ck(n.t===dt);ck(near(read(n,dt,tau),n.a));}ck(s.a===a&&s.t===0)}
for(const q of [0,.1,.5,.9,.999])for(const x of [-1,0,1,5])for(const target of [-2,0,2]){const r=settle(x,target,q,1e-6,8);ck(r.steps<=8);ck(r.stable===(Math.abs(r.x-target)<=1e-6));ck(near(r.x,target+(x-target)*q**r.steps));ck(Math.abs(r.x-target)<=Math.abs(x-target)+1e-12);if(!r.stable)ck(r.steps===8)}
reject(()=>read({a:.5,t:2},1,.35));reject(()=>read({a:.5,t:0},1,0));reject(()=>step({a:.5,t:0},1,.35,0,true));reject(()=>step({a:.5,t:0},1,.35,NaN,true));reject(()=>settle(1,0,1,1e-6,8));reject(()=>settle(1,0,.5,1e-6,9));return {assertions:count,halfLifeSeconds:.35*Math.log(2),remainingAfterOneSecond:Math.exp(-1/.35),scope:"Independent scalar numerical reference; not KATM/native execution"};
};
console.log(JSON.stringify(run(),null,2));
