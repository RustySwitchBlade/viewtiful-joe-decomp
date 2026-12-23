#include "game.h"
#include "game_entity.h"

void *fn_8009F844(s32 kind);
void fn_8012A478(void);
s32 fn_8012A4B0(void);
void fn_8012A368(s32);
void fn_800D79D8(void);
void fn_8018A344(s32, s32);
void fn_8009FEC0(s32, s32, s32);

void fn_80142C14(GameEntity *entity)
{
    f32 dt = lbl_803381B0->value52484;
    GameEntity *player = &lbl_802C6280;

    switch (entity->state91) {
    case 0:
        if (fn_8009F844(0xC) == NULL) {
            fn_8012A478();
            entity->state91++;
        }
        break;
    case 1:
        entity->valueA4 += dt;
        if (entity->valueA4 > 60.0f && fn_8012A4B0() != 0) {
            fn_8012A368(2);
            fn_800D79D8();
            entity->kind90 = 1;
            entity->state91 = 0;
            fn_8018A344(3, 3);
            fn_8009FEC0(0xC, 3, 6);
            fn_8009FEC0(0x27, 3, 6);
            fn_8009FEC0(0x28, 3, 6);
            fn_8009FEC0(0x29, 3, 6);
            fn_8009FEC0(0x2F, 4, 6);
            lbl_803381B0->flagsA80 |= 0x020C0000;
            player->flags8C &= ~0x1000;
        }
        break;
    }
}
