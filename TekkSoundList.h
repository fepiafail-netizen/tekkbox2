// Automatisch erzeugt aus tekklib.js (gen.cjs). Nicht von Hand bearbeiten.
#pragma once
#include "TekkSoundsCore.h"
namespace tekk {
inline const std::vector<Sound>& sounds() {
    static const std::vector<Sound> list = [] {
        std::vector<Sound> v;
        { Sound s; s.name = "HTK Standard"; s.cat = "Kick";
          s.isKick = true; s.kick = KickParams{ 30.0, 520.0, 0.026, 0.3, 0.18, 0.3, 0.35, 3000.0, 0.004, 22.0, 0, 2, 1400.0, 8.0, 9000.0, 30.0, 0.5 };
          v.push_back(s); }
        { Sound s; s.name = "HTK Tok"; s.cat = "Kick";
          s.isKick = true; s.kick = KickParams{ 32.0, 900.0, 0.014, 0.26, 0.11, 0.6, 0.6, 4500.0, 0.003, 35.0, 1, 3, 2200.0, 10.0, 11000.0, 35.0, 0.7 };
          v.push_back(s); }
        { Sound s; s.name = "HTK Rumpel"; s.cat = "Kick";
          s.isKick = true; s.kick = KickParams{ 28.0, 400.0, 0.04, 0.45, 0.3, 0.2, 0.2, 2500.0, 0.005, 14.0, 0, 2, 900.0, 6.0, 6000.0, 25.0, 0.4 };
          v.push_back(s); }
        { Sound s; s.name = "HTK Kurz"; s.cat = "Kick";
          s.isKick = true; s.kick = KickParams{ 33.0, 700.0, 0.018, 0.2, 0.08, 0.5, 0.5, 4000.0, 0.003, 40.0, 1, 2, 1800.0, 9.0, 12000.0, 40.0, 0.8 };
          v.push_back(s); }
        { Sound s; s.name = "HTK Schepper"; s.cat = "Kick";
          s.isKick = true; s.kick = KickParams{ 31.0, 650.0, 0.022, 0.31, 0.19, 0.7, 0.4, 3500.0, 0.004, 30.0, 2, 2, 2500.0, 12.0, 10000.0, 30.0, 0.6 };
          v.push_back(s); }
        { Sound s; s.name = "HTK Asym"; s.cat = "Kick";
          s.isKick = true; s.kick = KickParams{ 29.0, 580.0, 0.03, 0.32, 0.2, 0.4, 0.3, 3000.0, 0.004, 26.0, 3, 2, 1200.0, 9.0, 8000.0, 28.0, 0.65 };
          v.push_back(s); }
        { Sound s; s.name = "Kick Tok"; s.cat = "Kick";
          s.tones[0] = Tone{ 0, 900.0, 55.0, 0.012, 0.01, 0.18, 1.0 };
          s.nTones = 1;
          s.click = 0.5; s.drive = 12.0; s.hp = 30.0; s.lp = 12000.0; s.len = 0.3;
          v.push_back(s); }
        { Sound s; s.name = "Kick Gabber"; s.cat = "Kick";
          s.tones[0] = Tone{ 0, 1200.0, 60.0, 0.015, 0.02, 0.35, 1.0 };
          s.nTones = 1;
          s.click = 0.4; s.drive = 40.0; s.hp = 40.0; s.lp = 9000.0; s.len = 0.45;
          v.push_back(s); }
        { Sound s; s.name = "Kick Tekno"; s.cat = "Kick";
          s.tones[0] = Tone{ 0, 700.0, 50.0, 0.02, 0.03, 0.25, 1.0 };
          s.nTones = 1;
          s.click = 0.3; s.drive = 25.0; s.hp = 35.0; s.lp = 6000.0; s.len = 0.35;
          v.push_back(s); }
        { Sound s; s.name = "Kick Rumble"; s.cat = "Kick";
          s.tones[0] = Tone{ 0, 300.0, 42.0, 0.04, 0.03, 0.5, 1.0 };
          s.nTones = 1;
          s.click = 0.2; s.drive = 4.0; s.hp = 25.0; s.lp = 3000.0; s.len = 0.9;
          v.push_back(s); }
        { Sound s; s.name = "Kick 909"; s.cat = "Kick";
          s.tones[0] = Tone{ 0, 280.0, 52.0, 0.035, 0.005, 0.32, 1.0 };
          s.tones[1] = Tone{ 1, 180.0, 52.0, 0.02, 0.0, 0.05, 0.3 };
          s.nTones = 2;
          s.hasNoise = true; s.noise = Noise{ 2, 4000.0, 0.7, 0.01, 0.25, 0, 0.0 };
          s.click = 0.35; s.drive = 1.5; s.hp = 25.0; s.lp = 14000.0; s.len = 0.5;
          v.push_back(s); }
        { Sound s; s.name = "Kick 808"; s.cat = "Kick";
          s.tones[0] = Tone{ 0, 140.0, 45.0, 0.05, 0.02, 1.0, 1.0 };
          s.nTones = 1;
          s.click = 0.1; s.drive = 1.2; s.hp = 20.0; s.lp = 6000.0; s.len = 1.4;
          v.push_back(s); }
        { Sound s; s.name = "Kick Punch"; s.cat = "Kick";
          s.tones[0] = Tone{ 0, 500.0, 58.0, 0.02, 0.01, 0.2, 1.0 };
          s.nTones = 1;
          s.click = 0.45; s.drive = 3.0; s.hp = 30.0; s.lp = 10000.0; s.len = 0.35;
          v.push_back(s); }
        { Sound s; s.name = "Snare Tight"; s.cat = "Snare";
          s.tones[0] = Tone{ 1, 330.0, 200.0, 0.01, 0.0, 0.06, 0.6 };
          s.nTones = 1;
          s.hasNoise = true; s.noise = Noise{ 2, 2500.0, 0.7, 0.12, 0.8, 0, 0.0 };
          s.click = 0.0; s.drive = 1.5; s.hp = 120.0; s.lp = 14000.0; s.len = 0.3;
          v.push_back(s); }
        { Sound s; s.name = "Snare 909"; s.cat = "Snare";
          s.tones[0] = Tone{ 1, 320.0, 180.0, 0.015, 0.0, 0.08, 0.7 };
          s.tones[1] = Tone{ 1, 480.0, 330.0, 0.01, 0.0, 0.05, 0.35 };
          s.nTones = 2;
          s.hasNoise = true; s.noise = Noise{ 2, 1800.0, 0.7, 0.2, 0.7, 0, 0.0 };
          s.click = 0.0; s.drive = 1.2; s.hp = 100.0; s.lp = 16000.0; s.len = 0.45;
          v.push_back(s); }
        { Sound s; s.name = "Snare Rausch"; s.cat = "Snare";
          s.tones[0] = Tone{ 0, 220.0, 180.0, 0.01, 0.0, 0.04, 0.3 };
          s.nTones = 1;
          s.hasNoise = true; s.noise = Noise{ 3, 3000.0, 0.6, 0.25, 1.0, 0, 0.0 };
          s.click = 0.0; s.drive = 0.0; s.hp = 200.0; s.lp = 16000.0; s.len = 0.5;
          v.push_back(s); }
        { Sound s; s.name = "Snare Dist"; s.cat = "Snare";
          s.tones[0] = Tone{ 1, 250.0, 170.0, 0.01, 0.0, 0.08, 0.8 };
          s.nTones = 1;
          s.hasNoise = true; s.noise = Noise{ 2, 1500.0, 0.7, 0.15, 0.9, 0, 0.0 };
          s.click = 0.0; s.drive = 15.0; s.hp = 150.0; s.lp = 9000.0; s.len = 0.35;
          v.push_back(s); }
        { Sound s; s.name = "Snare Snappy"; s.cat = "Snare";
          s.tones[0] = Tone{ 1, 450.0, 260.0, 0.008, 0.0, 0.04, 0.5 };
          s.nTones = 1;
          s.hasNoise = true; s.noise = Noise{ 2, 5000.0, 0.8, 0.09, 0.9, 0, 0.0 };
          s.click = 0.0; s.drive = 0.0; s.hp = 300.0; s.lp = 16000.0; s.len = 0.25;
          v.push_back(s); }
        { Sound s; s.name = "Rimshot"; s.cat = "Snare";
          s.tones[0] = Tone{ 1, 1700.0, 1600.0, 0.001, 0.0, 0.012, 0.8 };
          s.tones[1] = Tone{ 2, 450.0, 450.0, 0.0, 0.0, 0.015, 0.3 };
          s.nTones = 2;
          s.hasNoise = true; s.noise = Noise{ 3, 3000.0, 2.0, 0.008, 0.3, 0, 0.0 };
          s.click = 0.0; s.drive = 2.0; s.hp = 300.0; s.lp = 16000.0; s.len = 0.12;
          v.push_back(s); }
        { Sound s; s.name = "Clap Tight"; s.cat = "Clap";
          s.nTones = 0;
          s.hasNoise = true; s.noise = Noise{ 3, 1200.0, 0.9, 0.12, 1.0, 3, 0.009 };
          s.click = 0.0; s.drive = 0.0; s.hp = 300.0; s.lp = 16000.0; s.len = 0.35;
          v.push_back(s); }
        { Sound s; s.name = "Clap Gro" "\xC3" "" "\x9F" ""; s.cat = "Clap";
          s.nTones = 0;
          s.hasNoise = true; s.noise = Noise{ 3, 1000.0, 0.7, 0.35, 1.0, 4, 0.012 };
          s.click = 0.0; s.drive = 0.0; s.hp = 200.0; s.lp = 16000.0; s.len = 0.8;
          v.push_back(s); }
        { Sound s; s.name = "Clap Snap"; s.cat = "Clap";
          s.nTones = 0;
          s.hasNoise = true; s.noise = Noise{ 3, 2200.0, 1.2, 0.07, 1.0, 2, 0.006 };
          s.click = 0.0; s.drive = 0.0; s.hp = 600.0; s.lp = 16000.0; s.len = 0.2;
          v.push_back(s); }
        { Sound s; s.name = "Snap"; s.cat = "Clap";
          s.nTones = 0;
          s.hasNoise = true; s.noise = Noise{ 3, 2000.0, 1.5, 0.02, 1.0, 0, 0.0 };
          s.click = 0.3; s.drive = 0.0; s.hp = 800.0; s.lp = 16000.0; s.len = 0.08;
          v.push_back(s); }
        { Sound s; s.name = "Hat 808 zu"; s.cat = "Hat";
          s.nTones = 0;
          s.hasNoise = true; s.noise = Noise{ 2, 9000.0, 0.7, 0.03, 0.3, 0, 0.0 };
          s.hasMetal = true; s.metal = Metal{ 205.3, 7000.0, 0.045, 1.0 };
          s.click = 0.0; s.drive = 0.0; s.hp = 20.0; s.lp = 16000.0; s.len = 0.15;
          v.push_back(s); }
        { Sound s; s.name = "Hat 808 offen"; s.cat = "Hat";
          s.nTones = 0;
          s.hasNoise = true; s.noise = Noise{ 2, 9000.0, 0.7, 0.25, 0.3, 0, 0.0 };
          s.hasMetal = true; s.metal = Metal{ 205.3, 7000.0, 0.35, 1.0 };
          s.click = 0.0; s.drive = 0.0; s.hp = 20.0; s.lp = 16000.0; s.len = 0.9;
          v.push_back(s); }
        { Sound s; s.name = "Hat Metall"; s.cat = "Hat";
          s.nTones = 0;
          s.hasMetal = true; s.metal = Metal{ 330.0, 6000.0, 0.08, 1.0 };
          s.click = 0.0; s.drive = 3.0; s.hp = 20.0; s.lp = 16000.0; s.len = 0.2;
          v.push_back(s); }
        { Sound s; s.name = "Hat Rausch"; s.cat = "Hat";
          s.nTones = 0;
          s.hasNoise = true; s.noise = Noise{ 2, 8000.0, 0.7, 0.035, 1.0, 0, 0.0 };
          s.click = 0.0; s.drive = 0.0; s.hp = 20.0; s.lp = 16000.0; s.len = 0.12;
          v.push_back(s); }
        { Sound s; s.name = "Hat Offen Rausch"; s.cat = "Hat";
          s.nTones = 0;
          s.hasNoise = true; s.noise = Noise{ 2, 7000.0, 0.7, 0.3, 1.0, 0, 0.0 };
          s.click = 0.0; s.drive = 0.0; s.hp = 20.0; s.lp = 16000.0; s.len = 0.7;
          v.push_back(s); }
        { Sound s; s.name = "Shaker"; s.cat = "Hat";
          s.nTones = 0;
          s.hasNoise = true; s.noise = Noise{ 3, 6500.0, 1.0, 0.06, 1.0, 0, 0.0 };
          s.click = 0.0; s.drive = 0.0; s.hp = 3000.0; s.lp = 16000.0; s.len = 0.15;
          v.push_back(s); }
        { Sound s; s.name = "Ride"; s.cat = "Hat";
          s.nTones = 0;
          s.hasNoise = true; s.noise = Noise{ 3, 7000.0, 0.8, 0.6, 0.25, 0, 0.0 };
          s.hasMetal = true; s.metal = Metal{ 260.0, 4000.0, 0.9, 0.6 };
          s.click = 0.0; s.drive = 0.0; s.hp = 20.0; s.lp = 16000.0; s.len = 1.8;
          v.push_back(s); }
        { Sound s; s.name = "Crash"; s.cat = "Hat";
          s.nTones = 0;
          s.hasNoise = true; s.noise = Noise{ 2, 4000.0, 0.7, 1.2, 0.8, 0, 0.0 };
          s.hasMetal = true; s.metal = Metal{ 280.0, 5000.0, 1.0, 0.4 };
          s.click = 0.0; s.drive = 0.0; s.hp = 20.0; s.lp = 16000.0; s.len = 2.2;
          v.push_back(s); }
        { Sound s; s.name = "Tekk Perc"; s.cat = "Perc";
          s.tones[0] = Tone{ 0, 900.0, 350.0, 0.01, 0.0, 0.06, 1.0 };
          s.nTones = 1;
          s.click = 0.0; s.drive = 10.0; s.hp = 200.0; s.lp = 8000.0; s.len = 0.15;
          v.push_back(s); }
        { Sound s; s.name = "Cowbell"; s.cat = "Perc";
          s.tones[0] = Tone{ 2, 540.0, 540.0, 0.0, 0.0, 0.12, 0.5 };
          s.tones[1] = Tone{ 2, 800.0, 800.0, 0.0, 0.0, 0.12, 0.5 };
          s.nTones = 2;
          s.click = 0.0; s.drive = 1.5; s.hp = 400.0; s.lp = 3500.0; s.len = 0.4;
          v.push_back(s); }
        { Sound s; s.name = "Clave"; s.cat = "Perc";
          s.tones[0] = Tone{ 0, 2500.0, 2500.0, 0.0, 0.0, 0.03, 1.0 };
          s.nTones = 1;
          s.click = 0.0; s.drive = 0.0; s.hp = 20.0; s.lp = 16000.0; s.len = 0.1;
          v.push_back(s); }
        { Sound s; s.name = "Woodblock"; s.cat = "Perc";
          s.tones[0] = Tone{ 1, 1100.0, 900.0, 0.005, 0.0, 0.04, 1.0 };
          s.nTones = 1;
          s.click = 0.0; s.drive = 0.0; s.hp = 20.0; s.lp = 16000.0; s.len = 0.12;
          v.push_back(s); }
        { Sound s; s.name = "Conga hoch"; s.cat = "Perc";
          s.tones[0] = Tone{ 0, 420.0, 330.0, 0.015, 0.0, 0.15, 1.0 };
          s.nTones = 1;
          s.click = 0.1; s.drive = 0.0; s.hp = 20.0; s.lp = 16000.0; s.len = 0.35;
          v.push_back(s); }
        { Sound s; s.name = "Conga tief"; s.cat = "Perc";
          s.tones[0] = Tone{ 0, 300.0, 220.0, 0.02, 0.0, 0.2, 1.0 };
          s.nTones = 1;
          s.click = 0.1; s.drive = 0.0; s.hp = 20.0; s.lp = 16000.0; s.len = 0.45;
          v.push_back(s); }
        { Sound s; s.name = "Bongo"; s.cat = "Perc";
          s.tones[0] = Tone{ 0, 650.0, 500.0, 0.008, 0.0, 0.09, 1.0 };
          s.nTones = 1;
          s.click = 0.0; s.drive = 0.0; s.hp = 20.0; s.lp = 16000.0; s.len = 0.2;
          v.push_back(s); }
        { Sound s; s.name = "Tom hoch"; s.cat = "Perc";
          s.tones[0] = Tone{ 0, 300.0, 180.0, 0.06, 0.0, 0.25, 1.0 };
          s.nTones = 1;
          s.hasNoise = true; s.noise = Noise{ 1, 3000.0, 0.7, 0.02, 0.15, 0, 0.0 };
          s.click = 0.0; s.drive = 0.0; s.hp = 20.0; s.lp = 16000.0; s.len = 0.6;
          v.push_back(s); }
        { Sound s; s.name = "Tom tief"; s.cat = "Perc";
          s.tones[0] = Tone{ 0, 180.0, 95.0, 0.08, 0.0, 0.35, 1.0 };
          s.nTones = 1;
          s.hasNoise = true; s.noise = Noise{ 1, 2000.0, 0.7, 0.02, 0.15, 0, 0.0 };
          s.click = 0.0; s.drive = 0.0; s.hp = 20.0; s.lp = 16000.0; s.len = 0.8;
          v.push_back(s); }
        { Sound s; s.name = "Metal Perc"; s.cat = "Perc";
          s.tones[0] = Tone{ 0, 700.0, 700.0, 0.0, 0.0, 0.25, 0.6 };
          s.tones[1] = Tone{ 0, 1823.0, 1823.0, 0.0, 0.0, 0.18, 0.4 };
          s.tones[2] = Tone{ 0, 2950.0, 2950.0, 0.0, 0.0, 0.1, 0.3 };
          s.nTones = 3;
          s.click = 0.0; s.drive = 0.0; s.hp = 20.0; s.lp = 16000.0; s.len = 0.5;
          v.push_back(s); }
        { Sound s; s.name = "Zap"; s.cat = "Perc";
          s.tones[0] = Tone{ 0, 3500.0, 90.0, 0.03, 0.0, 0.12, 1.0 };
          s.nTones = 1;
          s.click = 0.0; s.drive = 0.0; s.hp = 20.0; s.lp = 16000.0; s.len = 0.25;
          v.push_back(s); }
        { Sound s; s.name = "Laser"; s.cat = "Perc";
          s.tones[0] = Tone{ 2, 2400.0, 300.0, 0.06, 0.0, 0.15, 0.6 };
          s.nTones = 1;
          s.click = 0.0; s.drive = 0.0; s.hp = 20.0; s.lp = 6000.0; s.len = 0.3;
          v.push_back(s); }
        { Sound s; s.name = "Blip"; s.cat = "Perc";
          s.tones[0] = Tone{ 2, 1200.0, 1200.0, 0.0, 0.0, 0.04, 0.6 };
          s.nTones = 1;
          s.click = 0.0; s.drive = 0.0; s.hp = 20.0; s.lp = 5000.0; s.len = 0.08;
          v.push_back(s); }
        return v;
    }();
    return list;
}
} // namespace tekk
