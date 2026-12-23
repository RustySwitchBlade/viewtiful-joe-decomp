#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct Controller {
    u8 pad0[0x91];
    u8 state;
    u8 pad92[0x9C - 0x92];
    s16 fade;
    u8 pad9E[0x158 - 0x9E];
    void *effect;
    u8 pad15C[0x1A4 - 0x15C];
    s16 value1A4;
} Controller;

/* Overlay block at Game+0xDF20; only its flag word is used here. */
typedef struct Overlay {
    u32 flags;
} Overlay;

/* GameEntity seen through the fields this file needs and the header doesn't name yet. */
typedef struct EntityFlags {
    u8 pad0[0x2C4];
    u32 flags2C4;
} EntityFlags;

typedef struct GameHead {
    EntityFlags *entity0;
} GameHead;

GameEntity *fn_8009F844(s32);
void fn_8009FEC0(s16, s16, s32);
void fn_800FE8C0(GameEntity *, s32, s32);
int fn_800E348C(GameEntity *, int, int, int, int);
void fn_8009FC30(s32 id, u32 mask, s32 set);
void fn_8019837C(Controller *);
void fn_8019874C(Controller *);
void fn_80198C6C(Controller *);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
void fn_800FD838(GameEntity *);
s32 fn_80129D10(s32, s32);
void fn_8019CAC0(void *);
void fn_80189AD4(void);
void fn_8009FC80(void);
void fn_8018A744(void *, s32);
void fn_800FC5E0(s32);
void fn_8012A1C0(s32);
s32 fn_8012A200(s32);
void fn_8012A0E4(s32, s32);
void fn_8019CF9C(void *);

extern u8 lbl_8026E945[];

void fn_80197F40(Controller *e) {
    GameEntity *player = &lbl_802C6280;
    f32 dist = 0.0f;
    Overlay *overlay = (Overlay *)((u8 *)lbl_803381B0 + 0xDF20);
    u32 *active = (u32 *)((u8 *)lbl_803381B0 + 0x4C2E0);
    GameEntity *boss;
    u32 i;

    switch (e->state) {
    case 0:
        boss = fn_8009F844(0);
        if (boss != NULL) {
            fn_8009FEC0(0, 3, 6);
            fn_8009FEC0(0x38, 3, 6);
            dist = boss->transform.position.z - player->transform.position.z;
            if (dist < 0.0f) {
                dist = -dist;
            }
            if (dist < 150.0f && dist > 60.0f) {
                fn_800FE8C0(boss, 6, 0);
                fn_800E348C(boss, 0, 0, 0x11, 0xF);
                AT(u32, boss, 0x2C4) |= 0x40000;
                fn_800FE8C0(player, 1, 0);
                if (boss->transform.position.z > player->transform.position.z) {
                    player->angle2EC = 0.0f;
                } else {
                    player->angle2EC = 3.14159274f;
                }
                lbl_803381B0->flagsA70 |= 0x08000010;
                fn_8009FC30(0x1D, 4, 0);
                e->state++;
            }
        }
        break;
    case 1:
        lbl_803381B0->flagsA8C |= 0x80000;
        if (fn_8009F844(0) != NULL) {
            player->angle194 = 0.0f;
            player->angle2EC = 0.0f;
        }
        fn_8019837C(e);
        fn_8019874C(e);
        fn_80198C6C(e);
        for (i = 0; i < lbl_803381B0->worldObjectCount; i++) {
            if ((active[(s32)i >> 5] >> (i & 0x1F)) & 1) {
                GameWorldObject *obj = &lbl_803381B0->worldObjects[i];
                if (obj->type222 != 0x11E) {
                    obj->value22C |= 0x40000;
                }
            }
        }
        break;
    case 2:
        lbl_803381B0->flagsA8C &= ~0x80000;
        for (i = 0; i < lbl_803381B0->worldObjectCount; i++) {
            if ((active[(s32)i >> 5] >> (i & 0x1F)) & 1) {
                GameWorldObject *obj = &lbl_803381B0->worldObjects[i];
                if (obj->type222 != 0x11E) {
                    obj->value22C &= ~0x40000;
                }
            }
        }
        fn_8009FC30(0x1D, 4, 1);
        overlay->flags &= ~2;
        ((EntityFlags *)player)->flags2C4 &= ~0x40000;
        ((GameHead *)lbl_803381B0)->entity0->flags2C4 &= ~0x40000;
        e->fade = fn_800E28FC(0x14000000, 0xFF, 0, 0x50, 0);
        lbl_803381B0->flagsA98 |= 0x1000;
        lbl_803381B0->flagsA70 &= ~0x10;
        AT(u32, lbl_803381B0, 0xA88) |= 0x200000;
        fn_800FD838(player);
        fn_80129D10(0, 0x84);
        AT(u32, lbl_803381B0, 0x104) |= 0x10000000;
        fn_8019CAC0(e->effect);
        e->state++;
        if (AT(u8, player, 0x10E4) == 0) {
            fn_80189AD4();
        }
        fn_8009FC80();
        fn_8018A744(e, 0);
        lbl_803381B0->flagsA8C &= ~0x08000000;
        if (lbl_8026E945[0] > 0x50) {
            fn_800FC5E0(1);
            lbl_803381B0->flagsA98 |= 0x800000;
        }
        if (e->value1A4 > 0) {
            AT(u32, lbl_803381B0, 0xF4) |= 8;
        }
        lbl_803381B0->flagsA98 &= ~0x200240;
        lbl_803381B0->flagsA8C &= ~0x400000;
        fn_8012A1C0(0);
        break;
    case 3:
        if (fn_8012A200(0) != 0) {
            fn_8012A0E4(0, 1);
            e->state++;
        }
        break;
    case 4:
        fn_8019CF9C(e);
        break;
    }
}
