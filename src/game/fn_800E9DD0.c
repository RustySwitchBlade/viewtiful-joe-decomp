#include "game_math.h"

f32 fn_800E9E94(f32 startTangent, f32 start, f32 end, f32 endTangent, f32 t);
void fn_800E9EF8(const GameVec3* previous, const GameVec3* current,
                 const GameVec3* next, GameVec3* out, f32 tension);

void fn_800E9DD0(const GameVec3* previous, const GameVec3* start,
                 const GameVec3* end, const GameVec3* next,
                 GameVec3* out, f32 t, f32 tension) {
    GameVec3 startTangent, endTangent;
    fn_800E9EF8(previous, start, end, &startTangent, tension);
    fn_800E9EF8(start, end, next, &endTangent, tension);
    out->x = fn_800E9E94(startTangent.x, start->x, end->x, endTangent.x, t);
    out->y = fn_800E9E94(startTangent.y, start->y, end->y, endTangent.y, t);
    out->z = fn_800E9E94(startTangent.z, start->z, end->z, endTangent.z, t);
}
