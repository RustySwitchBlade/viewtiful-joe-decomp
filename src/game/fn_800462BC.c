#include "game.h"

#define PI 3.1415927f
#define TAU 6.2831855f

/* An lbl_80216C80 entry: eight bytes, the first two the frame range fn_800FE6DC tests. */
typedef struct {
    u8 frame0;
    u8 frame1;
    u8 byte2;
    u8 byte3;
    u8 pad4;
    u8 sound5;
    u8 pad6;
    u8 sound7;
} GrabEntry;

/* An offset record (lbl_801F9F80): a position offset and a spin, one per 0x119 object spawned. */
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 spin;
} SparkOffset;

extern const GrabEntry lbl_80216C80[];
extern const u8 lbl_80216F34[];
extern const u8 lbl_80216F6C[];
extern const u8 lbl_80216FA4[];
extern const SparkOffset lbl_801F9F80[];

u32 fn_8019D630(void);
int fn_800E348C(GameEntity *, int, int, int, int);
int fn_80129E1C(GameEntity *, int, int);
f32 fn_800E93E8(f32, f32, f32);
int fn_800E36CC(void *);
int fn_800E95A8(const GameTransform *, const GameTransform *);
void fn_800E9668(GameTransform *, const GameVec3 *);
GameWorldObject *fn_800C503C(int, int, u32, int);
GameWorldObject *fn_800C513C(int, int, GameVec3 *);
void fn_800FE664(GameEntity *, const GrabEntry *);
int fn_800FE6DC(GameEntity *, const GrabEntry *, int);
void fn_800DD9A0(GameEntity *, const void *);
void fn_800A26D0(GameEntity *);
void fn_800FE808(GameEntity *, f32, f32);
void fn_800FE8D8(GameEntity *, int, int, int, int);
void fn_800FE8C0(GameEntity *, int, int);

/*
 * Per-frame handler that steps through state92: turns toward angle2EC, counts valueA4 down, sets value7EC from
 * heightA50 or heightA94, falls to referenceY, then spawns two type-0x128 objects and picks the next state.
 */
void fn_800462BC(GameEntity *e) {
    f32 step = lbl_803381B0->value52484;
    GameEntity *player = &lbl_802C6280;
    int index = e->flags98 & 3;
    int index3 = index * 3;
    int index4 = index + 4;
    GameWorldObject *object;
    f32 turn;
    f32 scale;

    switch (e->state92) {
    case 0:
        if (player->transform.position.z > e->transform.position.z) {
            e->angle2EC = 0.0f;
        } else {
            e->angle2EC = PI;
        }
        e->state92++;
    case 1:
        fn_800E36CC(e);
        turn = fn_800E93E8(e->transform.rotation.y, e->angle2EC, step * 0.15707964f);
        e->transform.rotation.y += turn;
        while (e->transform.rotation.y >= PI) {
            e->transform.rotation.y -= TAU;
        }
        while (e->transform.rotation.y <= -PI) {
            e->transform.rotation.y += TAU;
        }
        if (turn == 0.0f) {
            e->state92++;
        }
        break;
    case 2:
        fn_800E348C(e, 0, index3, 1, 8);
        player->count28E6++;
        e->state92++;
    case 3:
        fn_800E36CC(e);
        e->valueA4 -= step;
        if (e->valueA4 <= 0.0f) {
            e->state92++;
        }
        break;
    case 4:
        fn_800E348C(e, 3, 0, 0, index4);
        fn_80129E1C(e, 0xF, 0);
        fn_80129E1C(e, 6, 0);
        e->state7E7 = 1;
        if (e->transform.rotation.y < PI / 2) {
            e->transform.rotation.y = 0.0f;
        } else {
            e->transform.rotation.y = PI;
        }
        if (e->state93 != 1) {
            scale = e->heightA50 - e->transform.position.y;
            scale -= 250.0f;
            if (scale < 0.0f) {
                scale = 0.0f;
            }
            scale /= 50.0f;
            scale = scale * 0.15f + 0.95f;
            if (scale > 1.4f) {
                scale = 1.4f;
            }
            e->value7EC = scale * 16.0f;
            e->speed7F0 = 5.6f;
        } else {
            scale = e->heightA94 - e->transform.position.y;
            scale -= 250.0f;
            if (scale < 0.0f) {
                scale = 0.0f;
            }
            scale /= 50.0f;
            scale = scale * 0.15f + 0.95f;
            if (scale > 1.4f) {
                scale = 1.4f;
            }
            e->value7EC = scale * 16.0f;
        }
        e->flags7E8 = 0x80000100;
        if (e->transform.rotation.y <= PI / 2) {
            e->flags7E8 |= 0x2000000;
        } else {
            e->flags7E8 |= 0x1000000;
        }
        e->value7C4 = 0.0f;
        e->state92++;
    case 5:
        if (e->value7EC <= step * 5.0f) {
            fn_800E348C(e, 0x25, 0, 0, 6);
            e->state92 = 6;
        }
    case 6:
        fn_800E36CC(e);
        fn_800FE808(e, e->speed7F0 * step, e->transform.rotation.y);
        if (e->transform.position.y <= e->referenceY && e->state7E7 == 0 && e->value7EC <= 0.0f) {
            e->state92++;
        } else if (e->value7EC > 0.0f) {
            e->value7EC += step * 1.4f;
        } else {
            e->value7EC += step * 0.7f;
            if (e->state93 != 1) {
                e->speed7F0 = 3.7333333f;
            }
        }
        break;
    case 7:
        fn_800E348C(e, 5, 0, 0, 4);
        object = fn_800C503C(0x128, 1, e->value84, 0xD);
        if (object != NULL) {
            object->flags10C = 0x1040100;
            object->position90.z = 1.5f;
            object->vector58.y = 0.5f;
            object->value9C = 0.02f;
            object->valueD4 = 0x32;
        }
        object = fn_800C503C(0x128, 1, e->value84, 0x10);
        if (object != NULL) {
            object->flags10C = 0x1040100;
            object->position90.z = 1.5f;
            object->vector58.y = 0.5f;
            object->value9C = 0.02f;
            object->valueD4 = 0x32;
        }
        fn_80129E1C(e, 0x1C, 0);
        e->state92++;
    case 8:
        if (fn_800E36CC(e) != 0) {
            if (e->value1042 != 0) {
                fn_800FE8C0(e, 1, 0);
            } else {
                fn_800FE8C0(e, 1, 1);
            }
        }
        break;
    }
}

/*
 * Per-frame handler with two states: passes three records to fn_800DD9A0 while valueF4 is in the lbl_80216C80 frame
 * range, picks the next state once fn_800E36CC returns nonzero, and spawns up to three type-0x119 objects, one each
 * time valueA8 reaches 11.
 */
void fn_8004686C(GameEntity *e) {
    f32 step = lbl_803381B0->value52484;
    GameEntity *player = &lbl_802C6280;
    GameWorldObject *object;
    GameVec3 position;

    switch (e->state92) {
    case 0:
        fn_800FE664(e, lbl_80216C80);
        if ((s8)lbl_803381B0->resetArea[0x11] > 1) {
            fn_800E348C(e, 0x22, 0, 0x14, 3);
        } else {
            fn_800E348C(e, 0x22, 0, 0x10, 3);
        }
        if (e->state1041 == 1) {
            e->state830 = 0xFF;
        }
        e->countFB4 = 0;
        e->value796 = 0;
        e->valueA8 = 4.0f;
        e->toggle7D2 = 0;
        e->value7D3 = 0;
        e->value7C4 = 0.0f;
        if (e->transform.rotation.y < PI / 2) {
            e->transform.rotation.y = 0.0f;
        } else {
            e->transform.rotation.y = PI;
        }
        e->state92++;
    case 1:
        if (fn_800FE6DC(e, lbl_80216C80, e->value796) != 0) {
            fn_800DD9A0(e, lbl_80216F34);
            fn_800DD9A0(e, lbl_80216F6C);
            fn_800DD9A0(e, lbl_80216FA4);
        }
        if (e->valueF4 == 54.0f) {
            fn_80129E1C(e, 0x15, 0);
        }
        if ((f32)(s32)lbl_80216C80->frame1 < e->valueF4) {
            e->state830 = 0;
            if (e->state1041 == 1) {
                fn_800A26D0(e);
            }
        }
        if (fn_800E36CC(e) != 0) {
            e->value796 = 0;
            e->value7D6++;
            if (fn_800E95A8(&e->transform, &player->transform) != 0) {
                if (player->state7E7 != 0 && (fn_8019D630() & 1)) {
                    fn_800FE8D8(e, 1, 4, 2, 0);
                } else if (e->value7D6 > 5) {
                    fn_800FE8D8(e, 1, 1, 7, 0);
                } else {
                    fn_800FE8C0(e, 1, 1);
                }
            } else {
                fn_800FE8C0(e, 1, 10);
            }
        }
        fn_800E9668(&e->transform, &e->offset268);
        e->valueA8 += step;
        if (e->valueA8 >= 11.0f && e->value7D3 < 3) {
            e->valueA8 -= 11.0f;
            position.x = e->transform.position.x + 0.0f;
            position.y = e->transform.position.y + 155.0f;
            position.z = e->transform.position.z + 0.0f;
            object = fn_800C513C(0x119, 1, &position);
            if (object != NULL) {
                object->group24C = e->group794;
                object->flags248 |= 0x40000;
                object->position.x += lbl_801F9F80[e->toggle7D2].x;
                object->position.y += lbl_801F9F80[e->toggle7D2].y;
                if (e->transform.rotation.y < PI / 2) {
                    object->position.z -= lbl_801F9F80[e->toggle7D2].z;
                } else {
                    object->position.z += lbl_801F9F80[e->toggle7D2].z;
                }
                object->vector58.y = 1.3f;
                if (e->transform.rotation.y < PI / 2) {
                    object->vector74.x = -lbl_801F9F80[e->toggle7D2].spin * 360.0f / 4096.0f;
                    object->vector74.z = lbl_801F9F80[e->toggle7D2].spin * 360.0f / 4096.0f;
                } else {
                    object->vector74.x = lbl_801F9F80[e->toggle7D2].spin * 360.0f / 4096.0f;
                    object->vector74.z = -lbl_801F9F80[e->toggle7D2].spin * 360.0f / 4096.0f;
                }
                object->value9C = 0.1f;
                object->flagsD0 |= 0x2000;
                e->toggle7D2++;
                if (e->toggle7D2 > 2) {
                    e->toggle7D2 = 0;
                }
                e->value7D3++;
            }
        }
        break;
    }
}
