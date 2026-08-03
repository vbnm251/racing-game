#ifndef RACING_KEYCODES_H
#define RACING_KEYCODES_H

#include <cstdint>

namespace input::key {

using key_type = std::uint8_t;

constexpr key_type A = 4;
constexpr key_type B = 5;
constexpr key_type C = 6;
constexpr key_type D = 7;
constexpr key_type E = 8;
constexpr key_type F = 9;
constexpr key_type G = 10;
constexpr key_type H = 11;
constexpr key_type I = 12;
constexpr key_type J = 13;
constexpr key_type K = 14;
constexpr key_type L = 15;
constexpr key_type M = 16;
constexpr key_type N = 17;
constexpr key_type O = 18;
constexpr key_type P = 19;
constexpr key_type Q = 20;
constexpr key_type R = 21;
constexpr key_type S = 22;
constexpr key_type T = 23;
constexpr key_type U = 24;
constexpr key_type V = 25;
constexpr key_type W = 26;
constexpr key_type X = 27;
constexpr key_type Y = 28;
constexpr key_type Z = 29;

constexpr key_type SPACE = 44;
constexpr key_type ESCAPE = 41;
constexpr key_type RETURN = 40;
constexpr key_type UP = 82;
constexpr key_type DOWN = 81;
constexpr key_type LEFT = 80;
constexpr key_type RIGHT = 79;
constexpr key_type LSHIFT = 225;
constexpr key_type LCTRL = 224;
}  // namespace input::key

#endif  // RACING_KEYCODES_H