#include "game.h"
#include "game_entity.h"

/* The fields of the created object that fn_800F947C sets. */
typedef struct ItemObject {
    u8 pad0[0x98];
    f32 value98;
    u8 pad9C[0x114 - 0x9C];
    u32 item114;
    u8 pad118[0x248 - 0x118];
    u32 flags248;
    u8 group24C;
} ItemObject;

/* The word of the game state at 0xA64: one bit per item 7 and 14 to 20. */
typedef struct ItemFlags {
    u8 pad0[0xA64];
    u32 flagsA64;
} ItemFlags;

u8 fn_800FEA9C(u8* item);
s32 fn_80129D10(s32, s32);
s32 fn_800E2D54(f32 x, f32 y, f32 z, s32 a, s32 b, s32 c);
void fn_800A0DB0(GameVec3* origin, int amount, int randomVector, f32 angle);
ItemObject* fn_800C513C(s32, s32, GameVec3*);

/* The object types of items 0 to 7. */
const u16 lbl_80202D80[8] __attribute__((section(".rodata"))) = {0x5C, 0x5D, 0x5E, 0x5F, 0x5F, 0x60, 0x61, 0x24};

/*
 * Acts on an item number, which fn_800FEA9C may replace first: 8 to 10 go to fn_800E2D54, 11 to 13 to fn_800A0DB0, and
 * any other creates an object at the position. Does nothing for items above 0x56 or while flagsA70 has bit 0x08000000.
 * When always is 0, item 3 skips the call of fn_80129D10.
 */
void fn_800F947C(s32 always, GameVec3* position, u8 item) {
    GameEntity* player = &lbl_802C6280;
    ItemObject* object;
    u32 bit;

    if (item > 0x56 || (lbl_803381B0->flagsA70 & 0x08000000)) {
        return;
    }
    item = fn_800FEA9C(&item);
    if (item >= 8 && item <= 10) {
        if (always != 0 || item != 3) {
            fn_80129D10(0, 0x60);
        }
        fn_800E2D54(position->x, position->y, position->z, 0, item - 8, 2);
    } else if (item >= 11 && item <= 13) {
        if (always != 0 || item != 3) {
            fn_80129D10(0, 0x60);
        }
        if (item == 11) {
            fn_800A0DB0(position, 100, 1, 0.0f);
        } else if (item == 12) {
            fn_800A0DB0(position, 500, 1, 0.0f);
        } else if (item == 13) {
            fn_800A0DB0(position, 1000, 1, 0.0f);
        }
    } else if (item == 0x55) {
        object = fn_800C513C(0x74, 0x16, position);
        if (object != NULL) {
            object->item114 = item;
            object->value98 = 1.2f;
            object->flags248 |= 0x40000;
            object->group24C = player->group794;
            if (always != 0 || item != 3) {
                fn_80129D10(0, 0x60);
            }
        }
    } else if (item == 0x56) {
        object = fn_800C513C(0x3B, 0x16, position);
        if (object != NULL) {
            object->item114 = item;
            object->value98 = 1.2f;
            object->flags248 |= 0x40000;
            object->group24C = player->group794;
            if (always != 0 || item != 3) {
                fn_80129D10(0, 0x60);
            }
        }
    } else {
        bit = 0;
        switch (item) {
        case 7:
            bit = 1;
            break;
        case 14:
            bit = 2;
            break;
        case 15:
            bit = 4;
            break;
        case 16:
            bit = 8;
            break;
        case 17:
            bit = 0x10;
            break;
        case 18:
            bit = 0x20;
            break;
        case 19:
            bit = 0x40;
            break;
        case 20:
            bit = 0x80;
            break;
        }
        if (bit != 0) {
            ItemFlags* game = (ItemFlags*)lbl_803381B0;

            if (game->flagsA64 & bit) {
                item = 1;
            } else {
                item = 7;
                game->flagsA64 |= bit;
            }
        }
        object = fn_800C513C(lbl_80202D80[item], 0x16, position);
        if (object != NULL) {
            object->item114 = item;
            if (item == 4 || item == 5) {
                object->value98 = 1.9f;
            } else if (item != 3) {
                if (item == 7) {
                    object->value98 = 1.6f;
                } else {
                    object->value98 = 1.2f;
                }
            }
            object->flags248 |= 0x40000;
            object->group24C = player->group794;
            if (always != 0 || item != 3) {
                fn_80129D10(0, 0x60);
            }
        }
    }
}
