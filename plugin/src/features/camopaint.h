// Camouflage painted over the squad's own uniform pictures (camos.cpp). No picture of the game's is shipped: the player's own one goes
// in, the cloth of it gets another pattern, and folds, seams, straps, face and hands stay. Plain functions, no game code.
#pragma once
#include <cstdint>
#include <vector>

namespace camopaint {
constexpr int kSize = 512;
enum Pattern { kWoodlandDpm, kSand, kOlive, kBlack, kChocolateChip, kWoodlandM81, kNightDesert, kPatterns };
enum Part : uint8_t { kLeave, kCloth, kGear, kShirt, kBoots };
// rgb: kSize * kSize * 3, changed in place. folds: the soldier's normal map (x and y of each point, 2 bytes, half the size; empty = none).
// layout: 0 SAS with long sleeves, 5 rolled up (Jones, Foley); 1..4 Delta's Bradley, Connors, Jones, Foley.
void Paint(std::vector<uint8_t>& rgb, const std::vector<uint8_t>& folds, int layout, Pattern pattern);
}  // namespace camopaint
