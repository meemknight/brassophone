#include "../display.cpp"
#include <cstdio>
using namespace brassophone;
int main() {
    DisplayState state; display_reset(state);
    opxy::draw::Input in{};
    const opxy::SynthScreenInput input{in, false, {}, {}, {}};
    brassophone::Frame frame{};
    in.reduced_motion=1;
    display(state,input,frame);
    bool ok=opxy::draw::valid(frame);
    const auto closed=frame.nodes[0];
    const auto slide_closed=frame.nodes[2];
    const auto tube_closed=frame.nodes[11];
    const auto balloon_small=frame.nodes[10];
    for(unsigned i=15;i<63;++i) ok &= frame.nodes[i].paint==opxy::draw::Paint::hidden;
    in.parameters[0]=in.parameters[1]=in.parameters[2]=in.parameters[3]=0x7fffffff;
    display(state,input,frame);
    ok &= opxy::draw::valid(frame);
    ok &= frame.nodes[0].a!=closed.a || frame.nodes[0].b!=closed.b;
    ok &= frame.nodes[2].x>slide_closed.x;
    ok &= frame.nodes[11].a>tube_closed.a;
    ok &= frame.nodes[10].a>balloon_small.a;
    const auto frozen=frame.nodes[6];
    in.elapsed=64; display(state,input,frame);
    ok &= frame.nodes[6].a==frozen.a && frame.nodes[6].b==frozen.b;
    in.reduced_motion=0; display(state,input,frame);
    ok &= opxy::draw::valid(frame);
    ok &= frame.nodes[6].a!=frozen.a || frame.nodes[6].b!=frozen.b;
    if(!ok) std::puts("FAIL: horn controls, animation, reduced motion or frame bounds");
    return ok ? 0 : 1;
}

