#include "game.h"
#include "game_entity.h"

int fn_8004D6F4(GameEntity *, int, int);
void fn_8004E598(GameEntity *, int, int);
GameWorldObject *fn_800C503C(int type, int a, u32 b, int c);
int fn_800E348C(GameEntity *, int, int, int, int);
int fn_800E36CC(GameEntity *);
f32 fn_800E93E8(f32, f32, f32);
int fn_80129E1C(GameEntity *, int, int);
void PSVECAdd(GameVec3 *a, GameVec3 *b, GameVec3 *ab);
extern GameVec3 lbl_80217170;
extern GameVec3 lbl_802C62E0;

/* Steps through state92 0-3: turns towards angle2EC, spawns object 0x127 once valueA4 passes 30, and calls
 * fn_8004D6F4 when bit 0x10000 of flags174 is set. */
void fn_800502A8(GameEntity *e) {
    f32 dt = lbl_803381B0->value52484;
    u8 state = e->state92;
    GameWorldObject *object;

    e->valueA4 += dt;
    e->index9C++;
    switch (state) {
    case 0:
        fn_800E348C(e, 9, 0, 4, 4);
        fn_80129E1C(e, 6, 0);
        e->value796 = state;
        e->angle2EC = e->transform.position.z < lbl_802C62E0.z ? 1.5707964f : -1.5707964f;
        e->valueA4 = 0.0f;
        e->index9C = 15;
        e->state92++;
    case 1:
        if (e->valueA4 > 30.0f) {
            object = fn_800C503C(0x127, 0, e->value84, 3);
            if (object != NULL) {
                object->flags10C = 0x01040100;
                object->position90.z = e->scale80 * 3.0f;
                object->valueD4 = 100;
                PSVECAdd(&object->position, &lbl_80217170, &object->position);
            }
            e->state92++;
        }
        fn_800E36CC(e);
        e->transform.rotation.y += fn_800E93E8(e->transform.rotation.y, e->angle2EC, dt * 0.10471976f);
        while (e->transform.rotation.y >= 3.1415927f) {
            e->transform.rotation.y -= 6.2831855f;
        }
        while (e->transform.rotation.y <= -3.1415927f) {
            e->transform.rotation.y += 6.2831855f;
        }
        break;
    case 2:
        if (e->valueA4 > 40.0f) {
            fn_8004E598(e, 0, 0);
            e->state92++;
        }
    case 3:
        fn_800E36CC(e);
        e->transform.rotation.y += fn_800E93E8(e->transform.rotation.y, e->angle2EC, dt * 0.10471976f);
        while (e->transform.rotation.y >= 3.1415927f) {
            e->transform.rotation.y -= 6.2831855f;
        }
        while (e->transform.rotation.y <= -3.1415927f) {
            e->transform.rotation.y += 6.2831855f;
        }
        if (e->flags174 & 0x10000) {
            e->transform.rotation.y = e->transform.rotation.y > 0.0f ? 0.0f : 3.1415927f;
            e->value9E0 = 0.0f;
            fn_8004D6F4(e, 1, 1);
        }
        break;
    }
}
