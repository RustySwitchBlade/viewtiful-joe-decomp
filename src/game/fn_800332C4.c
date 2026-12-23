#include "game_math.h"

void PSVECScale(const GameVec3* src, GameVec3* dst, f32 scale);
void PSVECAdd(const GameVec3* a, const GameVec3* b, GameVec3* ab);

/* out = base + direction * scale */
void fn_800332C4(const GameVec3* base, const GameVec3* direction, GameVec3* out, f32 scale) {
    GameVec3 scaled;
    PSVECScale(direction, &scaled, scale);
    PSVECAdd(base, &scaled, out);
}
