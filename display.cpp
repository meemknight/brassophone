// Screen animation adapted from Brassophone's horn.c by nick (nvmsocool).
// Copyright (C) 2026 nick (nvmsocool). GPL-3.0-or-later; see LICENSE and UPSTREAM-NOTICE.
#include "display.h"
namespace brassophone {
namespace {
using namespace opxy;
using namespace opxy::draw;
inline i32 knob(i32 value) { return clamp(value, 0, 0x7fffffff) >> 16; }
inline Matrix around(i32 x, i32 y, i32 angle) {
    const Turn t = rotation(angle);
    Matrix m = {t.cos, t.sin, -t.sin, t.cos,
        x - floor_q10(t.cos*x - t.sin*y),
        y - floor_q10(t.sin*x + t.cos*y)};
    return m;
}
inline void set(Frame& frame, u32 n, Matrix m) { affine(frame,n,m,0,keep); }
}
inline void display_reset(DisplayState& state) { state.spinner=state.vibrato=0; }
inline void display(DisplayState& state, const opxy::draw::Input& input, Frame& frame) {
    using namespace opxy;
    using namespace opxy::draw;
    const i32 start=knob(input.parameters[0]);
    const i32 sweep=knob(input.parameters[1]);
    const i32 depth=knob(input.parameters[2]);
    const i32 rate=knob(input.parameters[3]);
    const i32 elapsed=clamp(input.elapsed,0,102);
    // Original advances the spinner at rate*dt/512 and the balloon's
    // vibrato at rate*dt/256, in 8192ths of a turn; elapsed is Q10 seconds.
    if (!input.reduced_motion) {
        const u32 step=static_cast<u32>(((rate*elapsed)>>10)*55/64);
        state.spinner=(state.spinner+step)%3600;
        if (depth) state.vibrato=(state.vibrato+step*2)%3600;
    }
    // OP-XY Start increases brightness, the reverse of the original blue knob.
    const i32 mute_angle=-(start*800/32767);
    set(frame,0,around(111073,31928,mute_angle)); // 108.47, 31.18
    set(frame,1,around(49910,64952,mute_angle));  // 48.74, 63.43
    const i32 extension=(sweep*54*unit)/32767;
    const Matrix slide={unit,0,0,unit,extension,0};
    for(u32 i=2;i<6;++i) set(frame,i,slide);
    const Matrix spinner=around(208210,97331,static_cast<i32>(state.spinner)); // 203.33, 95.05
    for(u32 i=6;i<10;++i) set(frame,i,spinner);
    i32 scale=256+depth*768/32767;
    if(depth && !input.reduced_motion) scale+=sine(static_cast<i32>(state.vibrato))*102/1024;
    const i32 bx=92805, by=116890; // 90.63, 114.15
    const Matrix balloon={scale,0,0,scale,bx-floor_q10(scale*bx),by-floor_q10(scale*by)};
    set(frame,10,balloon);
    // OP-1's screen draws four stretchable slide tubes over its SVG.
    const i32 tube_scale=unit+extension*unit/(20388); // 19.91 pixels in Q10
    const i32 tube_x=186532; // 182.16 in Q10
    const Matrix tubes={tube_scale,0,0,unit,tube_x-floor_q10(tube_scale*tube_x),0};
    for(u32 i=11;i<15;++i) set(frame,i,tubes);
    // Unlike the OP-1 display, the synth display API does not expose the
    // pitches held. Keep its pressed-key overlays hidden rather than inventing notes.
    const Matrix identity={unit,0,0,unit,0,0};
    for(u32 i=15;i<63;++i) { set(frame,i,identity); conceal(frame,i); }
}
}
