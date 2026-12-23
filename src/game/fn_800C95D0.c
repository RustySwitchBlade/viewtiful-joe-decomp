#include "game_math.h"

/* The words an effect keeps at 0x114 for its own handlers. 0x10 and 0x14 are used both as a position and as bytes. */
typedef struct EffectData {
    u8 pad0[2];
    u8 group;
    u8 index;
    f32 offsetX;
    f32 offsetY;
    u8 padC[0x10 - 0xC];
    union {
        GameVec3 position;
        struct {
            u8 value10;
            u8 pad11[3];
            u8 value14;
        } bytes;
    } u;
} EffectData;

typedef struct Effect {
    u8 pad0[0x40];
    GameVec3 position;
    u8 pad4C[0x98 - 0x4C];
    f32 value98;
    f32 value9C;
    f32 valueA0;
    u8 stateA4;
    u8 padA5[0xB4 - 0xA5];
    f32 valueB4;
    u8 padB8[0xC4 - 0xB8];
    f32 valueC4;
    u8 padC8;
    u8 valueC9;
    u8 padCA[0x10C - 0xCA];
    u32 flags10C;
    u8 pad110[0x114 - 0x110];
    EffectData data;
    u8 pad130[0x222 - 0x130];
    u16 type222;
    u16 kind224;
    u16 value226;
    u8 pad228[0x388 - 0x228];
} Effect;

typedef struct Player {
    u8 pad0[0x1048];
    Effect *effect1048;
    u8 pad104C[0x1050 - 0x104C];
    Effect *effect1050;
    Effect *onesEffect;
    Effect *tensEffect;
    u8 pad105C[0x28F0 - 0x105C];
    u16 count28F0;
    u16 count28F2;
    u8 pad28F4[0x2900 - 0x28F4];
    s8 offset2900;
    s8 offset2901;
} Player;

typedef struct Game {
    u8 pad0[0x10];
    Effect *effects;
    u8 pad14[0x44 - 0x14];
    u32 effectCount;
    u8 pad48[0x4C2E0 - 0x48];
    u32 usedBits[1]; /* a bit per entry of effects; the length is not known */
} Game;

extern Game *lbl_803381B0;
extern Player lbl_802C6280;

Effect *fn_800C5228(s32 id, s32 tag, GameVec3 *position, s32 parent);
s32 fn_800C3358(void *object, s32 id);
void fn_8010EC3C(Effect *effect, s32 flags);

/* fn_800C9488's constant. */
const f32 lbl_80200B50 __attribute__((section(".rodata"))) = 1.0f;

/* Steps an effect until value98 falls below 0.009, then counts it on the player. Every tenth one raises count28F0
   (99 at most), whose two decimal digits pick the types of two effects, and marks the type 0x89 effects of its group. */
void fn_800C95D0(Effect *self) {
    Player *player = &lbl_802C6280;
    EffectData *data = &self->data;

    self->valueB4 = 100.0f;
    self->position.x += data->offsetX;
    self->position.y += data->offsetY;
    self->value98 += self->value9C;
    if (self->value98 < 0.009f) {
        s32 group;

        self->value226 = 21 - data->index;
        self->value98 = 0.7f;
        self->valueB4 = 255.0f;
        self->value9C = 0.0f;
        self->valueA0 = 0.0f;
        self->flags10C = 0x100;
        self->position.x = data->u.position.x;
        self->position.y = data->u.position.y + 5.0f;
        self->position.z = data->u.position.z;
        group = data->group;
        fn_8010EC3C(self, 0);
        data->u.bytes.value14 = 0;
        self->position.x = data->offsetX + player->offset2900;
        /* The original tests value10 here, with the same result either way. */
        if (data->u.bytes.value10 != 0) {
            self->position.y = data->offsetY;
        } else {
            self->position.y = data->offsetY;
        }
        self->position.y += player->offset2901;
        self->valueC9 = 7;
        self->stateA4 = 1;
        player->count28F2++;
        if (player->count28F2 > 9) {
            u32 *used = lbl_803381B0->usedBits;
            GameVec3 position;
            Effect *effect;
            s32 i;

            player->count28F2 = 0;
            player->count28F0++;
            if (player->count28F0 > 99) {
                player->count28F0 = 99;
            }
            effect = player->effect1050;
            if (effect == NULL) {
                position.x = 268.0f;
                position.y = 128.0f;
                position.z = 0.0f;
                effect = fn_800C5228(0xF2, 7, &position, 9);
                if (effect != NULL) {
                    fn_8010EC3C(effect, 0);
                }
                player->effect1050 = effect;
            }
            effect = player->onesEffect;
            if (effect != NULL) {
                effect->type222 = player->count28F0 % 10 + 0xF2;
                effect->kind224 = player->count28F0 % 10 + 0xF2;
            } else {
                position.x = 250.0f;
                position.y = 128.0f;
                position.z = 0.0f;
                effect = fn_800C5228(player->count28F0 % 10 + 0xF2, 7, &position, 9);
                if (effect != NULL) {
                    fn_8010EC3C(effect, 0);
                }
                player->onesEffect = effect;
            }
            if (player->count28F0 > 9) {
                effect = player->tensEffect;
                if (effect != NULL) {
                    effect->type222 = player->count28F0 / 10 + 0xF2;
                    effect->kind224 = player->count28F0 / 10 + 0xF2;
                } else {
                    position.x = 232.0f;
                    position.y = 128.0f;
                    position.z = 0.0f;
                    effect = fn_800C5228(player->count28F0 / 10 + 0xF2, 7, &position, 9);
                    if (effect != NULL) {
                        fn_8010EC3C(effect, 0);
                    }
                    player->tensEffect = effect;
                }
            }
            effect = player->effect1048;
            if (effect == NULL) {
                position.x = 250.0f;
                position.y = 110.0f;
                position.z = 0.0f;
                effect = fn_800C5228(0xC2, 7, &position, 10);
                if (effect != NULL) {
                    effect->value98 = 1.4f;
                    fn_8010EC3C(effect, 0);
                }
            }
            player->effect1048 = effect;
            for (i = 0; (u32)i < lbl_803381B0->effectCount; i++) {
                if ((used[i >> 5] >> (i & 31)) & 1) {
                    effect = &lbl_803381B0->effects[i];
                    if (fn_800C3358(effect, 0x89) != 0 && group == effect->data.group) {
                        effect->valueC9 = 1;
                        effect->stateA4 = 1;
                        effect->value226--;
                    }
                }
            }
        }
    }
    self->valueB4 *= self->valueC4;
}
