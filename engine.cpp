// Adapted from Brassophone by nick (nvmsocool), copyright 2026.
// GPL-3.0-or-later; see LICENSE and UPSTREAM-NOTICE.
#include "core.h"
#include <opxy_generated/brassophone/parameters.hpp>
#include "warp_table.h"
#include "sine_table.h"
namespace brassophone {
using opxy::i32; using opxy::u32;
namespace {
inline i32 mul(i32 a, i32 b) { return (a * b) >> 15; }
inline i32 row(i32 s, i32 c) { return s <= 32 ? warp_half[s][c] : 32768 - warp_half[64-s][c]; }
inline i32 sine(u32 phase) { const u32 i=phase>>22, f=(phase>>7)&32767; return sine_table[i]+mul(sine_table[i+1]-sine_table[i],f); }
inline i32 limit(u32 inc) {
    const u32 base=24050035u;
    if (inc<=base) return 32767;
    i32 oct=0; while (inc>=2*base) { inc>>=1; ++oct; }
    i32 f=static_cast<i32>(((inc-base)>>6)*2857u>>15);
    i32 l=f+mul(mul(f,32768-f),11357);
    i32 cut=oct*9216+mul(l,9216);
    return cut>=32767 ? 0 : 32767-cut;
}
}
inline void start(Voice& v, Shared&, u32) { v = {}; }
inline void initialize(Voice& v, Shared& s, u32 owner) { start(v,s,owner); }
inline void destroy(Voice&, Shared&, u32) {}
inline void render(Voice& v, Shared&, u32, opxy::Output out, opxy::Parameters p, opxy::Pitch pitch) {
    const params::Values controls{p};
    const i32 a = controls.start().toQ31() >> 16;
    const i32 width = controls.sweep().toQ31() >> 16;
    const i32 depth = controls.vibrato().toQ31() >> 16;
    const i32 rate = controls.rate().toQ31() >> 16;
    // The start control increases brightness, reversing the original OP-1 knob.
    const i32 target=mul(a,32767-width);
    if (!v.initialized) { v.start=target; v.sweep=width; v.initialized=1; }
    const i32 maxwarp=limit(pitch[0]);
    const i32 vibamt=mul(mul(depth,depth),1784);
    const u32 vibinc=static_cast<u32>(((3116530 >> 7) * mul(rate,rate)) >> 8);
    for (unsigned n=0;n<opxy::block_frames;++n) {
        v.start+=(target-v.start)/64; v.sweep+=(width-v.sweep)/64;
        // The synth API has no per-voice envelope or gate. Use a fixed 120 ms
        // attack and fade vibrato in from 250 to 310 ms after note-on.
        const i32 env=v.age>=5292 ? 32767 : static_cast<i32>(v.age*32767u/5292u);
        const i32 fade=v.age<=11025 ? 0 : v.age>=13671 ? 32767 : static_cast<i32>((v.age-11025)*32767u/2646u);
        const i32 bend=mul(892,env)-892;
        const i32 vib=mul(sine(v.vibrato_phase),mul(vibamt,fade));
        v.vibrato_phase+=vibinc;
        const i32 mod=bend+vib;
        v.phase+=pitch[n]+static_cast<u32>((static_cast<i32>(pitch[n]>>13)*mod)>>2);
        const i32 amount=mul(v.start+mul(v.sweep,env),maxwarp);
        const i32 pos=amount*64, col=pos>>15, cf=pos&32767;
        const i32 s=static_cast<i32>(v.phase>>26), rf=static_cast<i32>((v.phase&0x3ffffffu)>>11);
        const i32 w0=row(s,col)+mul(row(s,col+1)-row(s,col),cf);
        const i32 w1=row(s+1,col)+mul(row(s+1,col+1)-row(s+1,col),cf);
        const i32 warped=w0+mul(w1-w0,rf);
        const i32 sample=sine(static_cast<u32>(warped)<<17);
        v.lowpass+=(sample-v.lowpass)/2;
        const i32 gain=warp_gain[col]+mul(warp_gain[col+1]-warp_gain[col],cf);
        i32 value=(v.lowpass*gain)>>14;
        if(value>32767)value=32767;
        if(value< -32767)value=-32767;
        out[n]=value*8192;
        if(v.age<13671) ++v.age;
    }
}
}

