const TL=require('./tekklib.js');
const lit=s=>{let o='"';for(const b of Buffer.from(s,'utf8')){if(b>127)o+='" "\\x'+b.toString(16).toUpperCase()+'" "';else o+=String.fromCharCode(b)}return o+'"'};
const n=v=>{const s=String(v);return /[.e]/.test(s)?s:s+'.0'};
let c='// Automatisch erzeugt aus tekklib.js (gen.cjs). Nicht von Hand bearbeiten.\n#pragma once\n#include "TekkSoundsCore.h"\nnamespace tekk {\ninline const std::vector<Sound>& sounds() {\n    static const std::vector<Sound> list = [] {\n        std::vector<Sound> v;\n';
for(const s of TL.SOUNDS){c+='        { Sound s; s.name = '+lit(s.name)+'; s.cat = '+lit(s.cat)+';\n';
 if(s.kick){const k=s.kick;c+=`          s.isKick = true; s.kick = KickParams{ ${[k.note,k.ps,k.pd,k.len,k.dec,k.shape,k.click,k.ctone,k.clen,k.drive].map(n).join(', ')}, ${k.type}, ${k.stages}, ${[k.cf,k.cdb,k.lp,k.lc,k.loud].map(n).join(', ')} };\n`}
 else{s.tones.forEach((t,i)=>{c+=`          s.tones[${i}] = Tone{ ${t[0]}, ${t.slice(1).map(n).join(', ')} };\n`});c+=`          s.nTones = ${s.tones.length};\n`;
  if(s.noise)c+=`          s.hasNoise = true; s.noise = Noise{ ${s.noise[0]}, ${[s.noise[1],s.noise[2],s.noise[3],s.noise[4]].map(n).join(', ')}, ${s.noise[5]}, ${n(s.noise[6])} };\n`;
  if(s.metal)c+=`          s.hasMetal = true; s.metal = Metal{ ${s.metal.map(n).join(', ')} };\n`;
  c+=`          s.click = ${n(s.click)}; s.drive = ${n(s.drive)}; s.hp = ${n(s.hp)}; s.lp = ${n(s.lp)}; s.len = ${n(s.len)};\n`}
 c+='          v.push_back(s); }\n'}
c+='        return v;\n    }();\n    return list;\n}\n} // namespace tekk\n';process.stdout.write(c)
