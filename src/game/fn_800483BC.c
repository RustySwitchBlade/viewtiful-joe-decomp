#include "game.h"

#define PI 3.1415927f
#define TAU 6.2831855f

/* World object data at 0x114: a flag word, then a copy of the entity's 0x90..0x93 bytes. */
typedef struct {
    u32 flags;
    u8 kind90;
    u8 state91;
    u8 state92;
    u8 state93;
} ObjectOwnerData;

extern u8 lbl_80216FDC[];

int fn_800E348C(GameEntity *, int, int, int, int);
int fn_80129E1C(GameEntity *, int, int);
f32 fn_800E93E8(f32, f32, f32);
int fn_800E36CC(void *);
int fn_800E95A8(const GameTransform *, const GameTransform *);
f32 fn_800E90A4(const GameVec3 *, const GameVec3 *);
void fn_800E9668(GameTransform *, const GameVec3 *);
GameWorldObject *fn_800C503C(int, int, u32, int);
void fn_800EA618(void *, GameEntity *, int);
void fn_800DD9A0(GameEntity *, const void *);
void fn_800FE808(GameEntity *, f32, f32);
void fn_800C5C38(void *);
void fn_800A26D0(GameEntity *);
void fn_800A1B68(GameEntity *);
void fn_800FE8D8(GameEntity *, int, int, int, int);
void fn_800FE8C0(GameEntity *, int, int);

/* The last constant of fn_80048200, which loads it by name. */
const f32 lbl_801F9CF8 __attribute__((section(".rodata"))) = 60.0f;

/*
 * Per-frame handler that steps through state92: turns toward angle2EC, waits for valueA4 to run out, launches
 * with value7EC and lets it fall to referenceY, then spawns two type-0x128 objects. Bit 0x40 of flags7A8 is
 * cleared while position.y is at least 70 below angle7B0.
 */
void fn_800483BC(GameEntity *e) {
    GameEntity *player = &lbl_802C6280;
    f32 step = lbl_803381B0->value52484;
    GameWorldObject *object;
    f32 turn;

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
        e->angle7B0 = e->transform.position.y;
        break;
    case 2:
        fn_800E348C(e, 0, 0, 1, 4);
        e->value7C4 = 0.0f;
        e->valueA4 = player->count28E6 * 16 + 8;
        player->count28E6++;
        e->state92++;
    case 3:
        fn_800E36CC(e);
        e->valueA4 -= step;
        if (e->valueA4 <= 0.0f) {
            e->state92++;
            if ((e->flags2FC & 0xFF000000) != 0x7F000000) {
                fn_800FE8C0(e, 1, 1);
            }
        }
        break;
    case 4:
        fn_800E348C(e, 3, 0, 0x80000000, 4);
        e->flags7A8 |= 0x40;
        e->state7E7 = 1;
        if (e->transform.rotation.y < PI / 2) {
            e->transform.rotation.y = 0.0f;
        } else {
            e->transform.rotation.y = PI;
        }
        e->value7EC = 6.2999997f;
        e->speed7F0 = 0.0f;
        e->flags7E8 = 0x80000000;
        if (e->transform.rotation.y <= PI / 2) {
            e->flags7E8 = 0x82000000;
        } else {
            e->flags7E8 = 0x81000000;
        }
        fn_80129E1C(e, 0x1A, 0);
        fn_80129E1C(e, 0x1B, 0);
        e->state92++;
        break;
    case 5:
        if (e->value7EC <= step * 5.0f) {
            fn_800E348C(e, 0x25, 0, 0, 6);
            e->state92 = 6;
        }
    case 6:
        fn_800E36CC(e);
        if (e->transform.position.y <= e->referenceY && e->state7E7 == 0 && e->value7EC <= 0.0f) {
            e->state92++;
        } else {
            e->value7EC += step * (e->value7EC > 0.0f ? 1.4f : 0.7f);
        }
        break;
    case 7:
        fn_800E348C(e, 5, 0, 0x80000000, 4);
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
            fn_800FE8C0(e, 1, 1);
        }
        break;
    }
    if (e->angle7B0 - 70.0f >= e->transform.position.y) {
        e->flags7A8 &= ~0x40;
    }
}

/*
 * Per-frame handler that steps through state92: shifts 80 along z, spawns a type-0x2D5 object into objectFE0,
 * moves while turning toward angle2EC until valueA4 runs out or value796 is set, falls to referenceY, spawns
 * two type-0x128 objects and picks the next state.
 */
void fn_800488C8(GameEntity *e) {
    GameEntity *player = &lbl_802C6280;
    f32 step = lbl_803381B0->value52484;
    GameWorldObject *object;

    switch (e->state92) {
    case 0:
        fn_800E348C(e, 0x24, 0, 5, 5);
        e->value7C4 = 0.0f;
        if (player->transform.position.z > e->transform.position.z) {
            e->angle2EC = 0.0f;
        } else {
            e->angle2EC = PI;
        }
        fn_800A26D0(e);
        fn_800A1B68(e);
        e->flags7A8 &= ~0x100;
        e->value796 = 0;
        e->timer7DC = 0.0f;
        if (e->transform.rotation.y < PI / 2) {
            e->transform.rotation.y = 0.0f;
            e->transform.position.z += 80.0f;
        } else {
            e->transform.rotation.y = PI;
            e->transform.position.z -= 80.0f;
        }
        e->state7E7 = 1;
        e->speed7F0 = 7.2799997f;
        e->flags7E8 = 0x80000101;
        if (e->transform.rotation.y <= PI / 2) {
            e->flags7E8 = 0x82000101;
        } else {
            e->flags7E8 = 0x81000101;
        }
        e->valueA4 = 70.0f;
        object = fn_800C503C(0x2D5, 1, e->value84, 2);
        if (object != NULL) {
            ObjectOwnerData *data = (ObjectOwnerData *)&object->vector114;

            if (e->transform.rotation.y >= PI / 2) {
                object->flagsD0 |= 4;
            }
            object->flags10C = 0x1040100;
            object->valueD4 = -1;
            object->position90.z = 1.6f;
            fn_800EA618(&object->unk258, e, -1);
            data->flags |= 1;
            data->kind90 = e->kind90;
            data->state91 = e->state91;
            data->state92 = e->state92;
            data->state93 = e->state93;
        }
        e->objectFE0 = object;
        fn_80129E1C(e, 0x18, 0);
        fn_80129E1C(e, 0x19, 0);
        e->state92++;
    case 1:
        e->transform.rotation.y += fn_800E93E8(e->transform.rotation.y, e->angle2EC, step * 0.20943952f);
        while (e->transform.rotation.y >= PI) {
            e->transform.rotation.y -= TAU;
        }
        while (e->transform.rotation.y <= -PI) {
            e->transform.rotation.y += TAU;
        }
        if (fn_800E36CC(e) != 0) {
            fn_80129E1C(e, 0x19, 0);
        }
        e->value7EC = step * 1.8f;
        fn_800FE808(e, e->speed7F0 * step, e->transform.rotation.y);
        if (e->value796 == 0) {
            fn_800DD9A0(e, lbl_80216FDC);
        }
        e->valueA4 -= step;
        if (e->valueA4 <= 0.0f) {
            object = e->objectFE0;
            if (object != NULL) {
                fn_800C5C38(object);
            }
            e->objectFE0 = NULL;
            e->state92++;
        }
        if (e->value796 != 0) {
            e->state92 = 2;
        }
        break;
    case 2:
        if (fn_800E36CC(e) != 0) {
            e->state92++;
        }
        e->flags8C |= 0x8000;
        e->value7EC = step * 1.8f;
        break;
    case 3:
        fn_800E348C(e, 0x25, 0, 0x10, 2);
        if (e->state1041 == 1) {
            fn_800A26D0(e);
        }
        e->value7EC = 0.0f;
        e->state92++;
    case 4:
        fn_800E36CC(e);
        fn_800E9668(&e->transform, &e->offset268);
        if (e->transform.position.y <= e->referenceY && e->state7E7 == 0 && e->value7EC <= 0.0f) {
            e->state92++;
        } else {
            e->value7EC += step * (e->value7EC > 0.0f ? 1.4f : 0.7f);
        }
        break;
    case 5:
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
        e->value796 = 0;
        e->state92++;
    case 6:
        if (fn_800E36CC(e) != 0) {
            e->value7D6++;
            if (fn_800E95A8(&e->transform, &player->transform) != 0) {
                if (e->value7D6 > 5) {
                    fn_800FE8D8(e, 1, 1, 7, 0);
                } else {
                    fn_800FE8C0(e, 1, 1);
                }
            } else {
                fn_800FE8C0(e, 1, 10);
            }
        }
        break;
    }
}

/*
 * Per-frame handler that steps through state92: turns toward angle2EC, then counts finished waits in state93 until
 * the third, turns again if fn_800E95A8 returns 0, or changes state when fn_800E90A4 gives 32400 or less.
 */
void fn_80048EF8(GameEntity *e) {
    GameEntity *player = &lbl_802C6280;
    f32 step = lbl_803381B0->value52484;
    f32 turn;

    switch (e->state92) {
    case 0:
        fn_800E348C(e, 1, 0, 5, 3);
        if (player->transform.position.z > e->transform.position.z) {
            e->angle2EC = 0.0f;
        } else {
            e->angle2EC = PI;
        }
        e->state92++;
    case 1:
        fn_800E36CC(e);
        turn = fn_800E93E8(e->transform.rotation.y, e->angle2EC, step * 0.10471976f);
        e->transform.rotation.y += turn;
        while (e->transform.rotation.y >= PI) {
            e->transform.rotation.y -= TAU;
        }
        while (e->transform.rotation.y <= -PI) {
            e->transform.rotation.y += TAU;
        }
        if (turn == 0.0f) {
            e->state92 = 2;
        }
        break;
    case 2:
        fn_800E348C(e, 0, 0, 1, 6);
        e->value7C4 = 0.0f;
        e->state92++;
    case 3:
        if (fn_800E36CC(e) != 0) {
            e->state93++;
            if (e->state93 > 2) {
                fn_800FE8C0(e, 1, 5);
            }
        } else if (fn_800E95A8(&e->transform, &player->transform) == 0) {
            e->state92 = 0;
        } else if (fn_800E90A4(&e->transform.position, &player->transform.position) <= 32400.0f) {
            e->state95 = 0;
            fn_800FE8C0(e, 1, 1);
        }
        break;
    }
}

/* The first constant of fn_8004912C, which loads it by name. */
const f32 lbl_801F9D94 __attribute__((section(".rodata"))) = 0.0f;
