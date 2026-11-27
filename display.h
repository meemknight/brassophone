#pragma once
#include <opxy/draw.hpp>
namespace brassophone {
using Frame = opxy::draw::AffineFrame<0, 0, 63, 0, 1>;
struct DisplayState { opxy::u32 spinner, vibrato; };
}
