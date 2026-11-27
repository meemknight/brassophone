#include "../engine.cpp"
#include <cstdio>
using namespace brassophone;
static bool run(const opxy::i32 *p, opxy::u32 note, opxy::i32 *capture, unsigned blocks) {
    Voice v; Shared s; initialize(v,s,1); start(v,s,1);
    opxy::u32 pitch[opxy::block_frames];
    for (unsigned i=0;i<opxy::block_frames;++i) pitch[i]=note;
    bool sound=false;
    for(unsigned b=0;b<blocks;++b) {
        opxy::i32 out[opxy::block_frames];
        render(v,s,1,out,p,pitch);
        for(unsigned i=0;i<opxy::block_frames;++i) {
            if(out[i] < -268435456 || out[i] > 268435456) return false;
            sound |= out[i]!=0;
            if(capture) capture[b*opxy::block_frames+i]=out[i];
        }
    }
    return sound;
}
int main() {
    const opxy::i32 plain[8]={0,0,0,0};
    const opxy::i32 bright[8]={0x7fffffff,0,0,0};
    const opxy::i32 swept[8]={0,0x7fffffff,0,0};
    const opxy::i32 vibrato[8]={0,0,0x7fffffff,0x40000000};
    static opxy::i32 a[32000], b[32000], c[32000], d[32000];
    const unsigned blocks=500, size=blocks*opxy::block_frames;
    bool ok=run(plain,42852281u,a,blocks) && run(bright,42852281u,b,blocks)
        && run(swept,42852281u,c,blocks) && run(vibrato,42852281u,d,blocks);
    bool different_bright=false, different_sweep=false, vib_before=false, vib_after=false;
    for(unsigned i=0;i<size;++i) {
        different_bright |= a[i]!=b[i];
        different_sweep |= a[i]!=c[i];
        if(i<11025) vib_before |= a[i]!=d[i];
        if(i>15000) vib_after |= a[i]!=d[i];
    }
    ok &= different_bright && different_sweep && !vib_before && vib_after;
    ok &= run(bright,0xffffffffu,nullptr,2);
    if(!ok) std::puts("FAIL: sound, bounds, timbre or vibrato");
    return ok ? 0 : 1;
}
