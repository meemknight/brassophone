#pragma once
#include <opxy/hardware/AudioFormat.hpp>
namespace brassophone {
struct Voice { opxy::u32 phase, vibrato_phase, age; opxy::i32 lowpass, start, sweep; opxy::u32 initialized; };
struct Shared {};
}
