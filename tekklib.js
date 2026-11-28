/* Tekk Box Soundbibliothek: identisch zur C++-Version im VST (TekkSounds.h) */
const TL=(()=>{
const SR=44100;
const mtof=m=>440*Math.pow(2,(m-69)/12);
function rng(seed){let a=seed>>>0;return()=>{a=(a+0x6D2B79F5)>>>0;let t=Math.imul(a^(a>>>15),1|a)>>>0;t=((t+Math.imul(t^(t>>>7),61|t))>>>0^t)>>>0;return((t^(t>>>14))>>>0)/4294967296}}
function bq(type,f,q,db){const w=2*Math.PI*Math.min(f,SR*0.45)/SR,c=Math.cos(w),s=Math.sin(w),al=s/(2*q),A=Math.pow(10,db/40);let b0,b1,b2,a0,a1,a2;
 if(type===1){b0=(1-c)/2;b1=1-c;b2=b0;a0=1+al;a1=-2*c;a2=1-al}
 else if(type===2){b0=(1+c)/2;b1=-(1+c);b2=b0;a0=1+al;a1=-2*c;a2=1-al}
 else if(type===3){b0=al;b1=0;b2=-al;a0=1+al;a1=-2*c;a2=1-al}
 else{b0=1+al*A;b1=-2*c;b2=1-al*A;a0=1+al/A;a1=-2*c;a2=1-al/A}
 return[b0/a0,b1/a0,b2/a0,a1/a0,a2/a0]}
function filt(x,k){let x1=0,x2=0,y1=0,y2=0;for(let i=0;i<x.length;i++){const v=x[i],y=k[0]*v+k[1]*x1+k[2]*x2-k[3]*y1-k[4]*y2;x2=x1;x1=v;y2=y1;y1=y;x[i]=y}}
const TANH=Math.tanh;
/* Hardtekk-Kick (Kick Schmiede). type: 0 soft,1 hard,2 fold,3 asym */
function shape(t,v){if(t===1)return v>1?1:v<-1?-1:v;if(t===2)return Math.sin(v);if(t===3)return v>0?TANH(v):TANH(v*0.55)*1.25;return TANH(v)}
function kick(p,out){const N=out.length,f0=mtof(p.note),r=rng(1234);let ph=0;const dec=p.dec,pd=p.pd,sk=1+p.shape*6,sn=TANH(sk),cl=p.clen,hpA=Math.exp(-2*Math.PI*p.ctone/SR);let hy=0,hx=0;
 for(let i=0;i<N;i++){const t=i/SR,f=f0+(p.ps-f0)*Math.exp(-t/pd);ph+=2*Math.PI*f/SR;const env=t<0.0005?t/0.0005:t<0.008?1:Math.exp(-(t-0.008)/(dec*2.2));
  const n=r()*2-1;hy=hpA*(hy+n-hx);hx=n;out[i]=TANH(Math.sin(ph)*sk)/sn*env+hy*p.click*1.6*Math.exp(-t/cl)}
 const g=Math.pow(p.drive,1/p.stages)*(p.stages>1?1.3:1);
 for(let s=0;s<p.stages;s++){filt(out,bq(0,p.cf,0.9,p.cdb/p.stages));filt(out,bq(2,20,0.7,0));for(let i=0;i<N;i++)out[i]=shape(p.type,out[i]*g)}
 for(let i=0;i<N;i++){const t=i/SR;if(t>0.02)out[i]*=Math.exp(-(t-0.02)/dec)}
 filt(out,bq(2,p.lc,0.75,0));filt(out,bq(1,p.lp,0.707,0));
 let pk=0;for(let i=0;i<N;i++)pk=Math.max(pk,Math.abs(out[i]));const lg=(1+p.loud*2.2)/(pk||1);
 for(let i=0;i<N;i++){const v=out[i]*lg;out[i]=v>1?1:v<-1?-1:v}}
/* Rezepte. tones:[w(0 sine,1 tri,2 square),f0,f1,pitchDecay,hold,decay,level]
   noise:[filter(1 lp,2 hp,3 bp),freq,q,decay,level,bursts,spread]  metal:[baseFreq,hp,decay,level] */
const H=(name,cat,k)=>({name,cat,kick:k});
const R=(name,cat,o)=>Object.assign({name,cat,tones:[],noise:null,metal:null,click:0,drive:0,hp:20,lp:16000,len:.4},o);
const SOUNDS=[
 H('HTK Standard','Kick',{note:30,ps:520,pd:.026,len:.30,dec:.18,shape:.3,click:.35,ctone:3000,clen:.004,drive:22,type:0,stages:2,cf:1400,cdb:8,lp:9000,lc:30,loud:.5}),
 H('HTK Tok','Kick',{note:32,ps:900,pd:.014,len:.26,dec:.11,shape:.6,click:.6,ctone:4500,clen:.003,drive:35,type:1,stages:3,cf:2200,cdb:10,lp:11000,lc:35,loud:.7}),
 H('HTK Rumpel','Kick',{note:28,ps:400,pd:.04,len:.45,dec:.30,shape:.2,click:.2,ctone:2500,clen:.005,drive:14,type:0,stages:2,cf:900,cdb:6,lp:6000,lc:25,loud:.4}),
 H('HTK Kurz','Kick',{note:33,ps:700,pd:.018,len:.20,dec:.08,shape:.5,click:.5,ctone:4000,clen:.003,drive:40,type:1,stages:2,cf:1800,cdb:9,lp:12000,lc:40,loud:.8}),
 H('HTK Schepper','Kick',{note:31,ps:650,pd:.022,len:.31,dec:.19,shape:.7,click:.4,ctone:3500,clen:.004,drive:30,type:2,stages:2,cf:2500,cdb:12,lp:10000,lc:30,loud:.6}),
 H('HTK Asym','Kick',{note:29,ps:580,pd:.03,len:.32,dec:.20,shape:.4,click:.3,ctone:3000,clen:.004,drive:26,type:3,stages:2,cf:1200,cdb:9,lp:8000,lc:28,loud:.65}),
 R('Kick Tok','Kick',{tones:[[0,900,55,.012,.01,.18,1]],click:.5,drive:12,hp:30,lp:12000,len:.3}),
 R('Kick Gabber','Kick',{tones:[[0,1200,60,.015,.02,.35,1]],click:.4,drive:40,hp:40,lp:9000,len:.45}),
 R('Kick Tekno','Kick',{tones:[[0,700,50,.02,.03,.25,1]],click:.3,drive:25,hp:35,lp:6000,len:.35}),
 R('Kick Rumble','Kick',{tones:[[0,300,42,.04,.03,.5,1]],click:.2,drive:4,hp:25,lp:3000,len:.9}),
 R('Kick 909','Kick',{tones:[[0,280,52,.035,.005,.32,1],[1,180,52,.02,0,.05,.3]],noise:[2,4000,.7,.01,.25,0,0],click:.35,drive:1.5,hp:25,lp:14000,len:.5}),
 R('Kick 808','Kick',{tones:[[0,140,45,.05,.02,1.0,1]],click:.1,drive:1.2,hp:20,lp:6000,len:1.4}),
 R('Kick Punch','Kick',{tones:[[0,500,58,.02,.01,.2,1]],click:.45,drive:3,hp:30,lp:10000,len:.35}),
 R('Snare Tight','Snare',{tones:[[1,330,200,.01,0,.06,.6]],noise:[2,2500,.7,.12,.8,0,0],drive:1.5,hp:120,lp:14000,len:.3}),
 R('Snare 909','Snare',{tones:[[1,320,180,.015,0,.08,.7],[1,480,330,.01,0,.05,.35]],noise:[2,1800,.7,.2,.7,0,0],drive:1.2,hp:100,len:.45}),
 R('Snare Rausch','Snare',{tones:[[0,220,180,.01,0,.04,.3]],noise:[3,3000,.6,.25,1,0,0],hp:200,len:.5}),
 R('Snare Dist','Snare',{tones:[[1,250,170,.01,0,.08,.8]],noise:[2,1500,.7,.15,.9,0,0],drive:15,hp:150,lp:9000,len:.35}),
 R('Snare Snappy','Snare',{tones:[[1,450,260,.008,0,.04,.5]],noise:[2,5000,.8,.09,.9,0,0],hp:300,len:.25}),
 R('Rimshot','Snare',{tones:[[1,1700,1600,.001,0,.012,.8],[2,450,450,0,0,.015,.3]],noise:[3,3000,2,.008,.3,0,0],drive:2,hp:300,len:.12}),
 R('Clap Tight','Clap',{noise:[3,1200,.9,.12,1,3,.009],hp:300,len:.35}),
 R('Clap Groß','Clap',{noise:[3,1000,.7,.35,1,4,.012],hp:200,len:.8}),
 R('Clap Snap','Clap',{noise:[3,2200,1.2,.07,1,2,.006],hp:600,len:.2}),
 R('Snap','Clap',{noise:[3,2000,1.5,.02,1,0,0],click:.3,hp:800,len:.08}),
 R('Hat 808 zu','Hat',{metal:[205.3,7000,.045,1],noise:[2,9000,.7,.03,.3,0,0],len:.15}),
 R('Hat 808 offen','Hat',{metal:[205.3,7000,.35,1],noise:[2,9000,.7,.25,.3,0,0],len:.9}),
 R('Hat Metall','Hat',{metal:[330,6000,.08,1],drive:3,len:.2}),
 R('Hat Rausch','Hat',{noise:[2,8000,.7,.035,1,0,0],len:.12}),
 R('Hat Offen Rausch','Hat',{noise:[2,7000,.7,.3,1,0,0],len:.7}),
 R('Shaker','Hat',{noise:[3,6500,1,.06,1,0,0],hp:3000,len:.15}),
 R('Ride','Hat',{metal:[260,4000,.9,.6],noise:[3,7000,.8,.6,.25,0,0],len:1.8}),
 R('Crash','Hat',{metal:[280,5000,1.0,.4],noise:[2,4000,.7,1.2,.8,0,0],len:2.2}),
 R('Tekk Perc','Perc',{tones:[[0,900,350,.01,0,.06,1]],drive:10,hp:200,lp:8000,len:.15}),
 R('Cowbell','Perc',{tones:[[2,540,540,0,0,.12,.5],[2,800,800,0,0,.12,.5]],drive:1.5,hp:400,lp:3500,len:.4}),
 R('Clave','Perc',{tones:[[0,2500,2500,0,0,.03,1]],len:.1}),
 R('Woodblock','Perc',{tones:[[1,1100,900,.005,0,.04,1]],len:.12}),
 R('Conga hoch','Perc',{tones:[[0,420,330,.015,0,.15,1]],click:.1,len:.35}),
 R('Conga tief','Perc',{tones:[[0,300,220,.02,0,.2,1]],click:.1,len:.45}),
 R('Bongo','Perc',{tones:[[0,650,500,.008,0,.09,1]],len:.2}),
 R('Tom hoch','Perc',{tones:[[0,300,180,.06,0,.25,1]],noise:[1,3000,.7,.02,.15,0,0],len:.6}),
 R('Tom tief','Perc',{tones:[[0,180,95,.08,0,.35,1]],noise:[1,2000,.7,.02,.15,0,0],len:.8}),
 R('Metal Perc','Perc',{tones:[[0,700,700,0,0,.25,.6],[0,1823,1823,0,0,.18,.4],[0,2950,2950,0,0,.1,.3]],len:.5}),
 R('Zap','Perc',{tones:[[0,3500,90,.03,0,.12,1]],len:.25}),
 R('Laser','Perc',{tones:[[2,2400,300,.06,0,.15,.6]],lp:6000,len:.3}),
 R('Blip','Perc',{tones:[[2,1200,1200,0,0,.04,.6]],lp:5000,len:.08})];
const METAL=[1,304.4/205.3,369.6/205.3,522.7/205.3,540/205.3,800/205.3];
function osc(w,ph){const s=Math.sin(ph);if(w===1)return Math.asin(s)*2/Math.PI;if(w===2)return TANH(s*6);return s}
/* id: Index in SOUNDS; tune: Halbtöne; decMul: 0.25..4; drv: 0..1 */
function render(id,tune,decMul,drv){const S=SOUNDS[id],k=Math.pow(2,tune/12);let out;
 if(S.kick){const p=Object.assign({},S.kick);p.note+=tune;p.dec*=decMul;p.len=Math.min(1.5,p.len*decMul);p.drive*=1+drv*2;out=new Float32Array(Math.floor(SR*p.len));kick(p,out)}
 else{const len=Math.min(4,S.len*decMul),N=Math.floor(SR*len),tmp=new Float32Array(N);out=new Float32Array(N);const r=rng(4321);
  for(const T of S.tones){let ph=0;const f0=T[1]*k,f1=T[2]*k,pd=T[3],hold=T[4],dec=T[5]*decMul,lv=T[6];
   for(let i=0;i<N;i++){const t=i/SR,f=pd>0?f1+(f0-f1)*Math.exp(-t/pd):f1;ph+=2*Math.PI*f/SR;const a=t<0.001?t/0.001:1,e=t<hold?1:Math.exp(-(t-hold)/dec);out[i]+=osc(T[0],ph)*a*e*lv}}
  if(S.noise){const n=S.noise,dec=n[3]*decMul,b=n[5],sp=n[6];for(let i=0;i<N;i++)tmp[i]=r()*2-1;filt(tmp,bq(n[0],n[1]*k,n[2],0));
   for(let i=0;i<N;i++){const t=i/SR;let e;if(b>0){e=t<b*sp?Math.exp(-(t%sp)/0.004):Math.exp(-(t-b*sp)/dec)}else e=(t<0.0005?t/0.0005:1)*Math.exp(-t/dec);out[i]+=tmp[i]*e*n[4]}}
  if(S.metal){const m=S.metal,dec=m[2]*decMul,ph=[0,0,0,0,0,0];for(let i=0;i<N;i++){let v=0;for(let j=0;j<6;j++){ph[j]+=2*Math.PI*m[0]*k*METAL[j]/SR;v+=Math.sin(ph[j])>=0?1:-1}tmp[i]=v/6}
   filt(tmp,bq(2,m[1]*Math.min(k,1.5),0.7,0));filt(tmp,bq(2,m[1]*Math.min(k,1.5),0.7,0));for(let i=0;i<N;i++)out[i]+=tmp[i]*m[3]*Math.exp(-(i/SR)/dec)*2}
  if(S.click>0)for(let i=0;i<N;i++){const t=i/SR;out[i]+=(r()*2-1)*S.click*Math.exp(-t/0.0015)}
  const d=S.drive>0?S.drive*(1+drv*3):drv*20;if(d>0){const tn=TANH(d);for(let i=0;i<N;i++)out[i]=TANH(out[i]*d)/tn}
  filt(out,bq(2,S.hp,0.707,0));filt(out,bq(1,S.lp,0.707,0))}
 const N=out.length;let pk=0;for(let i=0;i<N;i++)pk=Math.max(pk,Math.abs(out[i]));const g=0.89/(pk||1);for(let i=0;i<N;i++)out[i]*=g;
 const fd=Math.min(N,Math.floor(SR*0.005));for(let i=0;i<fd;i++)out[N-1-i]*=0.5-0.5*Math.cos(Math.PI*i/fd);
 return out}
return{SOUNDS,render,SR}})();
if(typeof module!=='undefined')module.exports=TL;
