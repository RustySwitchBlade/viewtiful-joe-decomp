#include "game.h"
#include "game_entity.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

GameEntity *fn_800F49B4(s32);
void fn_8018A744(void *e, int a);
void fn_8010F5F8(GameEntity *);
void fn_800FE8C0(GameEntity *, int, int);
void fn_8018B500(s32, s32, s32);
void fn_8012A1C0(s32);
s32 fn_8012A200(s32);
void fn_8012A0E4(s32, s32);
void fn_8019CF9C(void *);

void fn_80152220(u8 *script)
{
    GameEntity *player = &lbl_802C6280;
    GameEntity *other = AT(GameEntity *, script, 0xD8);
    GameEntity *anchor = fn_800F49B4(0x61);

    switch (AT(u8, script, 0x91)) {
    case 0:
        fn_8018A744(script, 1);
        fn_8010F5F8(player);
        fn_800FE8C0(player, 1, 0x17);
        player->flags7A8 &= ~0x20;
        player->position184.z = anchor->position184.z - 200.0f;
        lbl_803381B0->flagsA78 |= 0x00800000;
        other->flags7A8 |= 1;
        fn_800FE8C0(other, 1, 4);
        other->position184.x = 0.0f;
        other->position184.y = player->position184.y;
        other->position184.z = anchor->position184.z + 500.0f;
        other->angle194 = 3.1415927f;
        lbl_803381B0->flagsA98 &= 0x7FFFFAFF;
        fn_8018B500(0x5E, 3, 1);
        if (AT(u8, script, 0x92) != 2) {
            fn_8012A1C0(0);
        }
        AT(u8, script, 0x91)++;
        break;
    case 1:
        if (AT(u8, script, 0x92) != 2) {
            if (fn_8012A200(0) != 0) {
                fn_8012A0E4(0, 6);
                fn_8019CF9C(script);
            }
        } else {
            fn_8019CF9C(script);
        }
        break;
    }
}
