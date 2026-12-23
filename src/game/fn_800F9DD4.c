#include "game.h"
#include "game_entity.h"

/* An object that fn_800C5228 returns, or that the player's lists point to. */
typedef struct Sprite {
    u8 pad0[0x40];
    GameVec3 position;
    u8 pad4C[0x9C - 0x4C];
    f32 value9C;
    u8 padA0[0x10B - 0xA0];
    u8 state10B;
} Sprite;

/* The player fields this function touches, by offset. */
typedef struct {
    u8 pad0[0x90];
    u8 kind;
    u8 pad91[0x7A8 - 0x91];
    u32 flags7A8;
    u8 pad7AC[0xFB8 - 0x7AC];
    Sprite *spritesFB8[32];
    u8 pad1038[0x10E4 - 0x1038];
    u8 value10E4;
    u8 pad10E5[0x111A - 0x10E5];
    s16 value111A;
    u8 pad111C[0x289C - 0x111C];
    s16 value289C;
    s16 value289E;
    u8 pad28A0[0x2902 - 0x28A0];
    u8 value2902;
} Player;

/* Fields of Game this function uses, by offset; game.h names only flagsA70 and value52484 of them. */
typedef struct {
    u8 pad0[0xE4];
    s16 valueE4;
    u8 padE6[0xF1 - 0xE6];
    s8 valueF1;
    u8 padF2[0x160 - 0xF2];
    u8 value160;
    u8 pad161[0xA70 - 0x161];
    u32 flagsA70;
    u8 padA74[0x52484 - 0xA74];
    f32 value52484;
} GameWords;
#define GW ((GameWords *)lbl_803381B0)

extern const f32 lbl_80202DDC[]; /* 10.0f; defined in fn_800F97A4.c, whose constants end with it */
extern const f32 lbl_80202DE0[]; /* 0.08f; defined in fn_800FA0AC.c, whose constants start with it */

Sprite *fn_800C5228(s32, s32, GameVec3 *, s32);

/* Below 20 and with the player's kind at 1, adds amount times 10 * value52484 (cut to an integer) to value289C. From 20
   on it clears value289C and, unless bit 0x100 of flagsA70 is set, doubles or quadruples amount by the state of the
   player and the game. For every 100 of it, it then takes one off the game's valueE4, stopping once that is below 0, and
   creates an object at the sprite that count selects, if there is one, and a second at the first one's position. The
   second call is made even when the first returned NULL. Does nothing while bit 0x10000000 of flags7A8 is set and
   value111A is above 0. */
void fn_800F9DD4(s32 amount) {
    Player *player = (Player *)&lbl_802C6280;
    f32 scale = GW->value52484;
    Sprite *sprite;
    u32 count;
    u32 i;
    s16 index;

    if ((player->flags7A8 & 0x10000000) && player->value111A > 0) {
        return;
    }
    if (amount < 20) {
        if (player->kind == 1) {
            scale *= lbl_80202DDC[0];
            player->value289C += amount * (s16)scale;
            player->value2902 = 100;
            player->value289E = 600;
        }
    } else {
        player->value289C = 0;
        player->value2902 = 10;
        if (GW->flagsA70 & 0x100) {
            return;
        }
        if (player->value10E4 == 0) {
            amount *= 2;
        }
        if (GW->valueF1 == 2) {
            amount *= 2;
        }
        if (GW->valueF1 == 3) {
            amount *= 4;
        }
        if (GW->value160 == 6) {
            amount *= 2;
        }
        count = amount / 100;
        for (i = 0; i < count; i++) {
            index = --GW->valueE4;
            if (index < 0) {
                return;
            }
            if (player->spritesFB8[index + 16] != NULL) {
                sprite = player->spritesFB8[index + 16];
                sprite->state10B = 4;
                sprite = fn_800C5228(0xE1, 1, &sprite->position, 8);
                if (sprite != NULL) {
                    sprite->value9C = lbl_80202DE0[0];
                }
                fn_800C5228(0xE1, 0x27, &sprite->position, 8);
            }
        }
    }
}
