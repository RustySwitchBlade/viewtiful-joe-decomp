#include "game.h"
#include "game_entity.h"

#define GAME lbl_803381B0

/* The object fn_8006F3B0 updates and the ones it spawns; only the fields used here. */
typedef struct LinkedObject {
    u8 pad0[0x40];
    GameVec3 position40;
    u8 pad4C[0x78 - 0x4C];
    f32 value78;
    u8 pad7C[0x84 - 0x7C];
    u32 value84;
    u8 pad88[0x98 - 0x88];
    f32 value98;
    u8 pad9C[0xAC - 0x9C];
    f32 speedAC;
    u8 padB0[0xB4 - 0xB0];
    f32 valueB4;
    u8 padB8[0xD0 - 0xB8];
    u32 flagsD0;
    s16 valueD4;
    u8 padD6[0x10C - 0xD6];
    u32 value10C;
    u8 pad110[0x222 - 0x110];
    u16 type222;
    u8 pad224[0x228 - 0x224];
    f32 value228;
    u8 pad22C[0x9B4 - 0x22C];
    s16 count9B4[4];
    u8 pad9BC[0x9D8 - 0x9BC];
    f32 timer9D8;
    u8 pad9DC[0xFB8 - 0x9DC];
    struct LinkedObject *linksFB8[4];
} LinkedObject;

LinkedObject *fn_800C503C(s32 type, s32 a, u32 b, s32 c);
void fn_8019CAC0(LinkedObject *object);
u32 fn_8019D630(void);
void PSVECAdd(GameVec3 *a, GameVec3 *b, GameVec3 *ab);

/* Spawns up to four objects at fixed offsets, the types cycling through 0x2D6-0x2DC by count9B4, and keeps them in
   linksFB8. An object already in a link slot is freed before the new one replaces it, if its type is one of those. */
void fn_8006F3B0(LinkedObject *e)
{
    GameVec3 offsets[2] = { { 0.0f, 170.0f, -603.0f }, { 0.0f, 103.0f, -580.0f } };
    f32 dt = GAME->value52484;
    LinkedObject *object;
    s16 i, j, k;
    s32 one = 1; /* matching aid: the original keeps both values of the second argument in registers */
    s32 zero;

    for (i = 0, zero = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            if (i == 0) {
                offsets[j].x = 200.0f;
            } else {
                offsets[j].x = -200.0f;
            }
            if (!(GAME->flagsAA4 & 0x40000000) && (e->timer9D8 += dt) > 5.0f) {
                e->timer9D8 = 0.0f;
                object = fn_800C503C(e->count9B4[j] + 0x2D6, (u8)one, e->value84, 0);
            } else {
                object = fn_800C503C(e->count9B4[j] + 0x2D6, (u8)zero, e->value84, 0);
            }
            if (object != NULL) {
                object->value10C = 0x1040500;
                object->flagsD0 |= 0x100090;
                object->valueD4 = -1;
                PSVECAdd(&object->position40, &offsets[j], &object->position40);
                object->value78 = -1.5707964f;
                object->value98 = e->speedAC + 0.3f;
                object->value228 = 2.0f;
                if (GAME->flagsAA4 & 0x40000000) {
                    object->valueB4 = 192.0f;
                } else {
                    object->valueB4 = 224.0f;
                }
                e->count9B4[i + j * 2] += fn_8019D630() % 1 + 1;
                if (e->count9B4[i + j * 2] > 6) {
                    e->count9B4[i + j * 2] = 0;
                }
                if (e->linksFB8[i + j * 2] != NULL) {
                    for (k = 0; k < 7; k++) {
                        if (e->linksFB8[i + j * 2]->type222 == 0x2D6 + k) {
                            fn_8019CAC0(e->linksFB8[i + j * 2]);
                            e->linksFB8[i + j * 2] = NULL;
                            break;
                        }
                    }
                }
                e->linksFB8[i + j * 2] = object;
            }
        }
    }
}
