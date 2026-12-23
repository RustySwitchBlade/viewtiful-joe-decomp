#include "game.h"
#include "game_entity.h"

GameEntity *fn_800C503C(int, int, u32, s8);
void fn_800EA618(void *, GameEntity *, s8);

void fn_8004AF6C(GameEntity *e, int kind) {
    s8 ids[] = { 1, 2, 9, 6, 5, 8, 4, 7, 16, 13, 12, 15, 11, 14, -1 };
    u32 i;
    s8 id;
    GameEntity *obj;

    for (i = 0; !(ids[i] & 0x80); i++) {
        id = ids[i];
        obj = fn_800C503C(kind, 4, *(u32 *)((u8 *)e + 0x84), id);
        *(e->links8B4 + i) = obj;
        if (obj != 0) {
            fn_800EA618((u8 *)obj + 0x258, e, id);
            if (id == 2) {
                *(f32 *)((u8 *)obj + 0x98) = 4.8f;
            } else if (id == 1) {
                *(f32 *)((u8 *)obj + 0x44) = 5.0f;
                *(f32 *)((u8 *)obj + 0x98) = 3.5f;
            } else if (id == 11 || id == 14) {
                *(f32 *)((u8 *)obj + 0x44) = -20.0f;
                *(f32 *)((u8 *)obj + 0x98) = 2.4f;
            } else if (id == 13 || id == 16) {
                *(f32 *)((u8 *)obj + 0x44) = -5.0f;
                *(f32 *)((u8 *)obj + 0x98) = 1.4f;
            } else if (id == 12 || id == 15) {
                *(f32 *)((u8 *)obj + 0x98) = 1.6f;
            } else if (id == 4 || id == 7) {
                *(f32 *)((u8 *)obj + 0x98) = 2.6f;
            } else if (id == 5 || id == 8) {
                *(f32 *)((u8 *)obj + 0x98) = 2.3f;
            } else {
                *(f32 *)((u8 *)obj + 0x98) = 2.0f;
            }
            *(f32 *)((u8 *)obj + 0x238) = 20.0f;
        }
    }
}
