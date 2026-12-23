#include "game.h"
#include "game_math.h"

typedef struct Attached {
    u8 pad0[0x40];
    GameVec3 position;
    u8 pad4C[0x74 - 0x4C];
    GameVec3 rotation;
    u8 pad80[0x8C - 0x80];
    GameMatrix *parent;
    u8 pad90[0xD0 - 0x90];
    u32 flags;
} Attached;

void PSMTXMultVec(GameMatrix m, GameVec3 *in, GameVec3 *out);
void PSMTXIdentity(GameMatrix m);
void PSMTXConcat(GameMatrix a, GameMatrix b, GameMatrix out);
void fn_800F89C4(GameMatrix m, GameVec3 rotation);
f64 fn_801B4340(f64 y, f64 x);
f64 fn_801B40E4(f64 x);

/* Moves the position (and, with flag 0x80, the rotation) through the parent matrix, wraps the angles to +-pi and
   points the parent at the matrix at 0x1988 of the game state. */
void fn_800C4358(Attached *e)
{
    GameMatrix m;

    if (e->parent != 0) {
        e->flags &= ~0x10;
        PSMTXMultVec(*e->parent, &e->position, &e->position);
        if (e->flags & 0x80) {
            PSMTXIdentity(m);
            fn_800F89C4(m, e->rotation);
            m[0][3] = e->position.x;
            m[1][3] = e->position.y;
            m[2][3] = e->position.z;
            PSMTXConcat(*e->parent, m, m);
            e->rotation.x = -fn_801B4340(-m[2][1], m[2][2]);
            e->rotation.y = -fn_801B40E4(m[2][0]);
            e->rotation.z = -fn_801B4340(-m[1][0], m[0][0]);
            while (e->rotation.x >= GAME_PI) {
                e->rotation.x -= GAME_TAU;
            }
            while (e->rotation.x <= -GAME_PI) {
                e->rotation.x += GAME_TAU;
            }
            while (e->rotation.y >= GAME_PI) {
                e->rotation.y -= GAME_TAU;
            }
            while (e->rotation.y <= -GAME_PI) {
                e->rotation.y += GAME_TAU;
            }
            while (e->rotation.z >= GAME_PI) {
                e->rotation.z -= GAME_TAU;
            }
            while (e->rotation.z <= -GAME_PI) {
                e->rotation.z += GAME_TAU;
            }
        }
        e->parent = (GameMatrix *)((u8 *)lbl_803381B0 + 0x1988);
    }
}
