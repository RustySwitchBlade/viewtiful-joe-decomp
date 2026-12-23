#include "game.h"

/* The object an entity's hit block points to. */
typedef struct HitSource {
    u8 pad0[0x38];
    u32 flags38;
} HitSource;

/* The entity's hit block at 0x5E8. */
typedef struct HitInfo {
    u8 pad0[0xC0];
    HitSource *sourceC0;
    u8 padC4[0x102 - 0xC4];
    s16 count102;
} HitInfo;

void fn_800FE8C0(GameEntity *, int, int);
void fn_800FE8D8(GameEntity *, int, int, int, int);
void fn_800A270C(GameEntity *, s32);

/* Chooses an entity's next state from its hit block, its own counters and the Game flags. */
void fn_80045A84(GameEntity *e) {
    HitInfo *hit = (HitInfo *)((u8 *)e + 0x5E8);
    f32 step = lbl_803381B0->value52484;
    GameEntity *player = &lbl_802C6280;
    HitSource *source;

    if (e->kind90 == 3) {
        return;
    }
    if ((s16)e->value1050 > 0 && hit->count102 != 0) {
        source = hit->sourceC0;
        if ((lbl_803381B0->flagsAA4 & 0x40000000) && lbl_803381B0->value52453 != 0) {
            if (lbl_803381B0->value5245A != 0 || (e->kind90 == 2 && e->state91 == 7)) {
                if (source->flags38 & 0x40) {
                    fn_800FE8C0(e, 2, 6);
                } else if (source->flags38 & 0x10) {
                    fn_800FE8C0(e, 2, 5);
                } else {
                    fn_800FE8C0(e, 2, 4);
                }
                fn_800A270C(e, 100);
            } else {
                fn_800FE8C0(e, 2, 7);
            }
            return;
        }
        if (source->flags38 & 0x400) {
            fn_800FE8C0(e, 2, 7);
            return;
        }
        if (e->state1041 == 1) {
            return;
        }
        if (e->value105D == 1) {
            fn_800A270C(e, 100);
        } else if (e->value105D == 0) {
            if (e->timer7DC <= 0.0f) {
                fn_800FE8C0(e, 1, 9);
            }
        }
        return;
    }
    if (hit->count102 == 0) {
        if ((e->kind90 == 2 && e->state91 == 6) || (e->kind90 == 2 && e->state91 == 5) ||
            (e->kind90 == 2 && e->state91 == 4)) {
            return;
        }
        if (e->value7C4 > 0.0f) {
            e->value7C4 -= step;
            if (e->value7C4 <= 0.0f && e->timer7DC <= 0.0f) {
                fn_800FE8C0(e, 1, 9);
            }
        }
        return;
    }
    if (e->state830 == 0xF0) {
        fn_800A270C(e, 100);
        if (e->valueFAC <= 0) {
            fn_800FE8C0(e, 3, 0);
        }
        return;
    }
    if (e->value1040 != 0) {
        source = hit->sourceC0;
        if ((lbl_803381B0->flagsAA4 & 0x40000000) && lbl_803381B0->value52453 != 0 &&
            e->kind90 == 2 && e->state91 == 7) {
            if (source->flags38 & 0x40) {
                fn_800FE8C0(e, 2, 6);
            } else if (source->flags38 & 0x10) {
                fn_800FE8C0(e, 2, 5);
            } else {
                fn_800FE8C0(e, 2, 4);
            }
            fn_800A270C(e, 100);
            if (e->valueFAC > 0) {
                if (player->state7E7 != 0) {
                    fn_800FE8D8(e, 1, 4, 2, 0);
                } else {
                    fn_800FE8C0(e, 1, 12);
                }
            }
            return;
        }
        if ((e->kind90 == 1 && e->state91 == 3) || (e->kind90 == 1 && e->state91 == 4) ||
            (e->kind90 == 1 && e->state91 == 5) || (e->kind90 == 1 && e->state91 == 12)) {
            return;
        }
        e->value7D7++;
        if (lbl_803381B0->flagsAA4 & 0x01000000) {
            if (e->value7D7 <= 5) {
                if (e->state7E7 != 0) {
                    fn_800FE8C0(e, 2, 2);
                } else {
                    fn_800FE8C0(e, 2, 0);
                }
                return;
            }
        } else if (e->value7D7 <= 2) {
            return;
        }
        if (e->timer7DC <= 0.0f) {
            if (e->state7E7 != 0) {
                fn_800FE8C0(e, 1, 12);
            } else {
                fn_800FE8C0(e, 1, 9);
            }
            e->value7D7 = 0;
        }
    } else {
        e->value7D8++;
        if (e->state830 != 0xFF) {
            fn_800A270C(e, 100);
        }
        if ((e->kind90 == 2 && e->state91 == 6) || (e->kind90 == 2 && e->state91 == 5) ||
            (e->kind90 == 2 && e->state91 == 4)) {
            return;
        }
        if (e->valueFAC <= 0) {
            fn_800FE8C0(e, 3, 0);
        }
    }
}
