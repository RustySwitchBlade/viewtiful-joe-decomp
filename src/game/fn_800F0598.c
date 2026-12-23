#include "game.h"
#include "game_entity.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef f32 Mtx34[3][4];

s32 fn_8019D630(void);
void fn_8012A78C(s32 *handle);
GameWorldObject *fn_800C513C(s32 id, s32 tag, GameVec3 *position);
void fn_800C52FC(GameWorldObject *effect, u32 a, int b, int c, int d, f32 e, f32 f, f32 g, f32 h);
void fn_800F89C4(Mtx34 m, GameVec3 rotation);
void PSMTXMultVec(Mtx34 m, GameVec3 *src, GameVec3 *dst);

void fn_800F0598(GameEntity *e)
{
    e->timerAC = 0.0f;
    e->timerB0 = 0.0f;
    e->kind90++;
}

/* Raises or lowers timerB0 by flag 0x40000000 of the word at 0x804 and turns the entity about y at that rate. From
   6.0 up it also spawns an object near vector19C at intervals that shorten as timerB0 grows. */
void fn_800F05B8(GameEntity *e)
{
    f32 dt = lbl_803381B0->value52484;
    GameVec3 position;
    f32 scales[3] = {30.0f, 40.0f, 25.0f};
    s32 ids[10] = {0x8130, 0x8131, 0x8132, 0x8133, 0x8134, 0x8135, 0x8136, 0x8137, 0x8138, 0x8139};
    Mtx34 rotation;
    GameVec3 velocity;
    f32 ratio;
    GameWorldObject *effect;

    if (AT(u32, e, 0x804) & 0x40000000) {
        e->timerB0 -= dt * 0.5f;
    } else {
        e->timerB0 += dt * 0.5f;
    }
    if (e->timerB0 > 24.0f) {
        e->timerB0 = 24.0f;
    }
    if (e->timerB0 < 0.0f) {
        e->timerB0 = 0.0f;
    }
    ratio = e->timerB0 / 24.0f;
    e->transform.rotation.y += e->timerB0 * 3.1415927f / 180.0f * dt;
    if (e->timerB0 >= 6.0f) {
        e->timerAC += dt;
        if (e->timerAC >= 255.0f - ratio * 255.0f + 5.0f) {
            e->timerAC = 0.0f;
            position.x = e->vector19C.x + (s8)((s8)fn_8019D630() % 100);
            position.y = e->vector19C.y + 0.0f;
            position.z = e->vector19C.z + (s8)((s8)fn_8019D630() % 100);
            effect = fn_800C513C(ids[(u8)((u32)fn_8019D630() % 5)], 0x20, &position);
            if (effect != NULL) {
                fn_800C52FC(effect, 0, 0x80, 0x10, 0, 1.0f, (u8)((u32)fn_8019D630() % 5) + 5, 0.0f,
                            scales[e->state95]);
                fn_800F89C4(rotation, e->transform.rotation);
                velocity.x = 0.0f;
                velocity.y = dt * 40.0f * ratio;
                velocity.z = 0.0f;
                PSMTXMultVec(rotation, &velocity, &effect->vector58);
                if (fn_8019D630() & 1) {
                    effect->flagsD0 |= 4;
                }
            }
        }
    } else {
        fn_8012A78C(&AT(s32, e, 0x848));
        fn_8012A78C(&AT(s32, e, 0x84C));
    }
}
