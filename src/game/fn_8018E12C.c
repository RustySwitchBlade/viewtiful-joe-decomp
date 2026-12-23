#include "game.h"

GameWorldObject *fn_800C513C(s32, s32, GameVec3 *);
void fn_800C52FC(GameWorldObject *, u32, s32, s32, s32, f32, f32, f32, f32);
s32 fn_8019D630(void);

/* Creates object 0x128 at the position with 50.0f added to y; sets bit 0x4 of its flagsD0 if fn_8019D630 returns an
   odd value. */
void fn_8018E12C(GameVec3 *position)
{
    GameVec3 pos = *position;
    GameWorldObject *object;

    pos.y += 50.0f;
    object = fn_800C513C(0x128, 0, &pos);
    if (object != NULL) {
        fn_800C52FC(object, 0, 0xF0, 5, 0, 0.96f, 2.0f, 0.04f, 0.0f);
        object->vector58.y = 4.0f;
        if (fn_8019D630() & 1) {
            object->flagsD0 |= 4;
        }
    }
}
