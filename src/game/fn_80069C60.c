#include "game.h"

/* Fields the shared structs don't name yet */
#define FLAGS114(game) (*(u32 *)((u8 *)(game) + 0x114))
#define VALUE304(e) (*(s32 *)((u8 *)(e) + 0x304))

void fn_800A3F44(GameEntity *, s32);
int fn_800E348C(GameEntity *, int, int, int, int);
s32 fn_80129D10(s32, s32);
int fn_800E36CC(GameEntity *);
GameEntity *fn_800F49B4(s32);
int fn_800E9704(s32, const GameEntity *);
void fn_800FE8C0(GameEntity *, s32, s32);

/* Steps state92 from 0 to 4: starts fn_800E348C with 0, waits for fn_800E36CC, sets and clears bits of the game's
   flagsA90 on the way, starts fn_800E348C with 2 and, when that is done too, calls fn_800FE8C0(e, 1, 0). */
void fn_80069C60(GameEntity *e) {
    GameEntity *other;

    switch (e->state92) {
    case 0:
        e->state830 = 0;
        fn_800A3F44(e, 1);
        if (!(FLAGS114(lbl_803381B0) & 0x100000)) {
            lbl_803381B0->flagsA90 |= 0x04000000;
        } else {
            lbl_803381B0->flagsA90 |= 0x01000000;
        }
        fn_800E348C(e, 0, 0, 0, 0);
        fn_80129D10(1, 0);
        fn_80129D10(1, 2);
        e->state92++;
        break;
    case 1:
        if (fn_800E36CC(e)) {
            e->valueA4 = 720.0f;
            lbl_803381B0->flagsA90 &= ~0x04000000;
            e->state92++;
        }
        break;
    case 2:
        if (lbl_803381B0->flagsA90 & 0x01000000) {
            if (FLAGS114(lbl_803381B0) & 0x100000) {
                lbl_803381B0->flagsA90 |= 0x02000000;
            }
            e->state92++;
        }
        break;
    case 3:
        other = fn_800F49B4(16);
        if (other != NULL && fn_800E9704(VALUE304(other), &lbl_802C6280)) {
            lbl_803381B0->flagsA90 &= ~0x02000000;
            fn_800E348C(e, 2, 0, 0, 0);
            fn_80129D10(1, 0);
            e->state92++;
        }
        break;
    case 4:
        if (fn_800E36CC(e)) {
            e->state830 = 0;
            fn_800FE8C0(e, 1, 0);
        }
        break;
    }
}
