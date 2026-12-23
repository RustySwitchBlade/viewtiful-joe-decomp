#include "game.h"
#include "game_entity.h"

GameEntity *fn_800C503C(s16, s8, s32, s32);
void fn_800EA618(void *a, void *b, int c);

void fn_800A5A8C(GameEntity *e) {
    u32 i;
    GameEntity *object;
    for (i = 0; i <= 4; i++) {
        object = fn_800C503C(0x11F, 4, *(s32 *)((u8 *)e + 0x84), 0);
        e->links8B4[i] = object;
        if (object != 0) {
            fn_800EA618((u8 *)object + 0x258, e, 0);
            *(f32 *)((u8 *)object + 0x98) = 2.0f;
            switch (i) {
            case 0:
                *(f32 *)((u8 *)object + 0x48) = 35.0f;
                break;
            case 1:
                *(f32 *)((u8 *)object + 0x48) = -35.0f;
                break;
            case 2:
                *(f32 *)((u8 *)object + 0x48) = 70.0f;
                break;
            case 3:
                *(f32 *)((u8 *)object + 0x48) = -70.0f;
                break;
            case 4:
                *(f32 *)((u8 *)object + 0x48) = 0.0f;
                break;
            }
        }
    }
}
