#include "game.h"

#define S32AT(p, o) (*(s32 *)((u8 *)(p) + (o)))

typedef struct StageControl {
    u8 pad0[0x91];
    u8 state91;
    u8 pad92[0x9C - 0x92];
    s16 value9C;
    u8 pad9E[0xD8 - 0x9E];
    GameEntity *entities[3];
} StageControl;

GameEntity *fn_800F47C8(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32);
GameEntity *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
s32 fn_800E99CC(s32, GameEntity *, s32);
s32 fn_80005378(s32, s32, f32);
s32 fn_80129D10(s32, s32);
int fn_80129E1C(GameEntity *, int, int);

/*
 * State 0 spawns four entities and keeps three of them. State 1 sets the second's value9E0 and value9EC from its
 * height, lowers the third while the id30C of the second or of the player equals the third's word at 0x304 and raises
 * it otherwise (height 710 to 720), and moves the first up to valueA4 + 450 while flag 0x20000000 in flagsA90 is set
 * (the third was below 710) and back down to valueA4 while it is clear. value9C is that flag's last value.
 */
void fn_8015CBD0(StageControl *control) {
    u8 state = control->state91;
    GameEntity *player = &lbl_802C6280;
    f32 step = lbl_803381B0->value52484;
    GameEntity *first = control->entities[0];
    GameEntity *second = control->entities[1];
    GameEntity *third = control->entities[2];
    s32 hit;

    switch (state) {
    case 0:
        first = fn_800F47C8(-1, 0x40007, 0xD3, 0, 0xFF, 0.0f, 100.0f, 955.0f, 9510.0f, 0x1000202, 0);
        control->entities[0] = first;
        if (first != NULL) {
            first->valueA4 = first->position184.y;
        }
        fn_800F47C8(-1, 0x40007, 0x94, 0, 0xFF, 0.0f, 100.0f, 955.0f, 9510.0f, 0x1000202, 0);
        second = fn_8009F3C4(-1, 0x6B707, 0x8A, 0, 0xFF, 0.0f, 0.0f, 880.0f, 9228.0f, 0x202, 0xFF, 0);
        control->entities[1] = second;
        second->flags8C &= ~0x1000;
        third = fn_8009F3C4(-1, 0x6B707, 0xB8, 0, 0xFF, 0.0f, 0.0f, 720.0f, 9320.0f, 0x202, 0xFF, 0);
        control->entities[2] = third;
        control->value9C = 0;
        control->state91++;
        break;
    case 1:
        if (second->position184.y >= 1000.0f) {
            second->value9EC = 9150.0f;
            second->value9E0 = 0.0f;
            second->position184.z = 9150.0f;
        }
        if (second->position184.y < 1000.0f && second->position184.y > 900.0f) {
            f32 t = (second->position184.y - 900.0f) / 100.0f;
            second->value9EC = t * -78.0f + 9228.0f;
            second->value9E0 = t * -100.0f + 100.0f;
        }
        if (second->position184.y <= 900.0f) {
            second->value9EC = 9228.0f;
            second->value9E0 = 100.0f;
        }
        hit = 0;
        if ((second->flags174 & 0x100000) && fn_800E99CC(S32AT(third, 0x304), second, 0) != 0) {
            hit = 1;
        }
        if ((player->flags174 & 0x100000) && fn_800E99CC(S32AT(third, 0x304), player, 0) != 0) {
            hit = 1;
        }
        if (hit) {
            third->position184.y -= step * 0.4f;
        } else {
            third->position184.y += step * 0.4f;
        }
        if (third->position184.y < 710.0f) {
            third->position184.y = 710.0f;
            if (!(lbl_803381B0->flagsA90 & 0x20000000)) {
                fn_80005378(2, 10, 10.0f);
                fn_80129D10(1, 5);
            }
            lbl_803381B0->flagsA90 |= 0x20000000;
        } else {
            lbl_803381B0->flagsA90 &= ~0x20000000;
        }
        if (third->position184.y > 720.0f) {
            third->position184.y = 720.0f;
        }
        if (lbl_803381B0->flagsA90 & 0x20000000) {
            if (first->position184.y != first->valueA4 + 450.0f) {
                first->position184.y += step * 10.0f;
                if (first->position184.y >= first->valueA4 + 450.0f) {
                    first->position184.y = first->valueA4 + 450.0f;
                    fn_80005378(2, 20, 20.0f);
                    fn_80129E1C(first, 2, 5);
                }
            }
            if (control->value9C != 1) {
                fn_80129E1C(first, 0, 5);
            }
            control->value9C = 1;
        } else {
            if (first->position184.y != first->valueA4) {
                first->position184.y -= step * 30.0f;
                if (first->position184.y <= first->valueA4) {
                    first->position184.y = first->valueA4;
                    fn_80005378(2, 20, 20.0f);
                    fn_80129E1C(first, 2, 5);
                }
            }
            if (control->value9C != 0) {
                fn_80129E1C(first, 0, 5);
            }
            control->value9C = 0;
        }
        break;
    }
}
