#include "game.h"
extern const f32 lbl_801FA994[];
extern const f32 lbl_801FA998[];
extern const f32 lbl_801FA99C[];
extern u8 lbl_80217930[];
extern u8 lbl_80217968[];
void fn_800DD9A0(GameEntity *, void *);
void fn_801A8D30(GameEntity *, f32);
int fn_800E348C(GameEntity *, int, int, int, int);
void fn_800FE8C0(GameEntity *, int, int);

void fn_800568C0(GameEntity *e) {
    *(u32 *)((u8 *)e + 0x8C) = (*(u32 *)((u8 *)e + 0x8C) & 0xFFFFF8FF) | 0x00100000;
    *(f32 *)((u8 *)e + 0x2E8) = lbl_801FA994[0];
    fn_800DD9A0(e, lbl_80217930);
    fn_800DD9A0(e, lbl_80217968);
    *(s16 *)((u8 *)e + 0xFAC) = 10;
    *(f32 *)((u8 *)e + 0x7C4) = lbl_801FA998[0];
    *(f32 *)((u8 *)e + 0x78) = lbl_801FA998[0];
    *(f32 *)((u8 *)e + 0x7C8) = lbl_801FA998[0];
    *(f32 *)((u8 *)e + 0x7C) = lbl_801FA998[0];
    *(f32 *)((u8 *)e + 0x7CC) = lbl_801FA998[0];
    *(s16 *)((u8 *)e + 0x832) = 10;
    *(f32 *)((u8 *)e + 0x80) = lbl_801FA998[0];
    fn_801A8D30(e, lbl_801FA99C[0]);
    fn_800E348C(e, 0, 0, 1, 0);
    fn_800FE8C0(e, 1, 0);
}
