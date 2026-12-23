/* fn_800FA4D4 adds the player's counts at 0x28EC and 0x28EE, times ten and times the byte at 0x28FF unless that is
   0, to the total at 0x28E8, clears the counts, sets stateA4 and valueC9 of the seven sprites at 0x1048 and drops
   them, and shows the amount as up to four digits. */
#include "game.h"

typedef struct SpriteData {
    u8 value0;
    u8 pad1;
    u8 row;
    u8 column;
    GameVec3 step;
    GameVec3 target;
} SpriteData;

typedef struct Sprite {
    u8 pad0[0x40];
    GameVec3 position40;
    u8 pad4C[0x98 - 0x4C];
    f32 value98;
    f32 value9C;
    f32 valueA0;
    u8 stateA4;
    u8 padA5[0xA8 - 0xA5];
    f32 valuesA8[4];
    u8 padB8[0xC9 - 0xB8];
    u8 valueC9;
    u8 padCA[0xD0 - 0xCA];
    u32 flagsD0;
    u8 padD4[0x10C - 0xD4];
    u32 state10C;
    u8 pad110[0x114 - 0x110];
    SpriteData data;
    u8 pad130[0x228 - 0x130];
    f32 value228;
} Sprite;

typedef struct Player {
    u8 pad0[0xFB8];
    Sprite *spritesFB8[45];
    u8 pad106C[0x10C4 - 0x106C];
    GameVec3 position10C4;
    u8 pad10D0[0x28E8 - 0x10D0];
    u32 total28E8;
    u16 count28EC;
    u16 count28EE;
    u16 count28F0;
    u16 count28F2;
    u16 count28F4;
    s16 count28F6;
    u8 pad28F8[0x28FF - 0x28F8];
    u8 count28FF;
} Player;

Sprite *fn_800C5228(s32, s32, GameVec3 *, s32);
u32 fn_8019D630(void);
void fn_800F9F8C(s32 show);
void fn_800FA434(void);
s32 fn_80129D10(s32, s32);

void fn_800FA4D4(Player *player, s32 show)
{
    GameVec3 position;
    Sprite *sprite;
    u32 digits = 0;
    u32 amount;
    u32 value;
    u32 i;
    s32 y;
    u8 multiplier = player->count28FF;
    s32 base = player->count28EE;

    if (multiplier != 0) {
        u32 scale = multiplier * 10;

        amount = (base + player->count28EC) * scale;
    } else {
        amount = (base + player->count28EC) * 10;
    }
    if (amount != 0) {
        /* Matching aid: the original compares the amount here and reuses the result further down. */
    }
    player->total28E8 += amount;
    fn_800FA434();
    player->count28EC = 0;
    player->count28EE = 0;
    player->count28F0 = 0;
    player->count28F2 = 0;
    player->count28F4 = 0;
    player->count28F6 = 0;
    for (i = 36; i < 43; i++) {
        sprite = player->spritesFB8[i];
        if (sprite != NULL) {
            sprite->valueC9 = 1;
            sprite->stateA4 = 1;
        }
        player->spritesFB8[i] = NULL;
    }
    fn_800F9F8C(show);
    if (amount != 0 && !(lbl_803381B0->flagsA70 & 0x8000000)) {
        position.z = 0.0f;
        if (multiplier > 1) {
            position.x = 276.0f;
            position.y = 78.0f;
            sprite = fn_800C5228(0x57, 0, &position, 7);
            if (sprite != NULL) {
                sprite->data.value0 = 3;
                sprite->value228 = 90.0f;
                sprite->flagsD0 |= 0x2000;
                sprite->value98 = 1.3f;
            }
            fn_80129D10(0, 0x68);
            y = 25;
            if (amount <= 200) {
                fn_80129D10(0, 0xA4);
            } else if (amount <= 500) {
                fn_80129D10(0, 0xA6);
            } else if (amount <= 1000) {
                fn_80129D10(0, 0xA8);
            } else if (amount <= 3000) {
                fn_80129D10(0, 0xAA);
            } else {
                fn_80129D10(0, 0xC6);
            }
        } else {
            y = -5;
        }
        if (amount > 999) {
            position.x = 236.0f;
        } else if (amount > 99) {
            position.x = 248.0f;
        } else {
            position.x = 264.0f;
        }
        position.y = y + 92;
        sprite = fn_800C5228(0x56, 0, &position, 8);
        if (sprite != NULL) {
            sprite->data.value0 = 3;
            sprite->value228 = 90.0f;
            sprite->flagsD0 |= 0x2000;
            if (multiplier > 1) {
                sprite->value98 = 0.85f;
            } else if (amount > 999) {
                sprite->value98 = 0.85f;
            } else if (amount > 99) {
                sprite->value98 = 0.7f;
            } else {
                sprite->value98 = 0.6f;
            }
        }
        value = amount;
        if (value > 9999) {
            value = 9999;
        }
        for (i = 0; i < 4; i++) {
            if (value % 10 != 0) {
                digits = i + 1;
            }
            value /= 10;
        }
        value = amount;
        if (value > 9999) {
            value = 9999;
        }
        for (i = 0; i < digits; i++) {
            position.x = 280 - i * 30;
            position.y = y + 98;
            sprite = fn_800C5228(value % 10 + 0x7F, 0, &position, 7);
            if (sprite != NULL) {
                sprite->data.value0 = 3;
                sprite->value228 = 90.0f;
                sprite->flagsD0 |= 0x2000;
            }
            value /= 10;
        }
        position.x = 384.0f;
        position.y = y + 112;
        sprite = fn_800C5228(0x75, 0, &position, 7);
        if (sprite != NULL) {
            sprite->data.value0 = 3;
            sprite->value228 = 90.0f;
            sprite->flagsD0 |= 0x2000;
        }
    }
}

/* Lowers the player's count at 0x28F6 and calls fn_800FA4D4 once it is 1 or less. Otherwise it lowers the one at 0x28F4,
   and when that reaches zero it makes as many sprites 0x89 as the count at 0x28EC says, adding each to the count at
   0x28EE, whose tens and ones give the sprite's row and column, and then clears the count at 0x28EC. */
void fn_800FA948(Player *player)
{
    GameVec3 position;
    Sprite *sprite;
    SpriteData *data;
    u32 i;
    u32 row;
    u32 value;
    f32 x;
    f32 frames = lbl_803381B0->value52484 * 10.0f;

    if (player->count28F6 > 0) {
        if (!(lbl_803381B0->flagsAA4 & 0x40000000)) {
            player->count28F6 -= (u32)frames;
        }
        if (player->count28F6 <= 1) {
            fn_800FA4D4(player, 1);
            return;
        }
    }
    if (player->count28F4 != 0) {
        player->count28F4--;
        if (player->count28F4 == 0) {
            for (i = 0; i < player->count28EC; i++) {
                value = (u8)(fn_8019D630() % 3);
                switch (value) {
                case 0:
                    fn_80129D10(0, 0x72);
                    break;
                case 1:
                    fn_80129D10(0, 0x73);
                    break;
                case 2:
                    fn_80129D10(0, 0x74);
                    break;
                }
                position.x = player->position10C4.x;
                position.y = player->position10C4.y + 50.0f;
                position.z = 0.0f;
                sprite = fn_800C5228(0x89, 0x14, &position, (u16)(21 - i));
                if (sprite != NULL) {
                    data = &sprite->data;
                    sprite->value98 = 2.0f;
                    sprite->valuesA8[0] = 243.0f;
                    sprite->valuesA8[1] = 136.0f;
                    sprite->valuesA8[2] = 244.0f;
                    sprite->valuesA8[3] = 190.0f;
                    sprite->value9C = -0.1f;
                    sprite->valueA0 = 1.0f;
                    sprite->state10C = 0x01040100;
                    row = player->count28EE / 10;
                    /* One variable for the column and the random pick above decides the pick's register. */
                    value = player->count28EE % 10;
                    data->row = row;
                    data->column = value;
                    x = value * 20 + 40.0f;
                    data->step.x = (x - sprite->position40.x) / 20.0f;
                    data->step.y = (100.0f - sprite->position40.y) / 20.0f;
                    data->step.z = 0.0f;
                    data->target.x = x;
                    data->target.y = 110.0f;
                    data->target.z = 0.0f;
                    lbl_803381B0->value9C8++;
                    player->count28EE++;
                }
            }
            player->count28EC = 0;
        }
    }
}
