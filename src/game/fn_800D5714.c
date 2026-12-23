#include "game.h"

/* The argument, 0x120 bytes: the sequence's state and a count of calls. */
typedef struct {
    u8 pad0[0x91];
    u8 state91;
    u8 state92;
    u8 pad93[0xA2 - 0x93];
    u16 countA2;
    u8 padA4[0xB8 - 0xA4];
    s32 handleB8; /* from fn_800E28FC */
    u8 padBC[0x120 - 0xBC];
} Sequence;

/* The block at Game+0xC20 (cleared by fn_800D62E0). */
typedef struct {
    u8 pad0[0x1A];
    s16 value1A;
    s16 value1C;
} Work;

typedef struct {
    u8 pad0[0xF8];
    s32 valueF8;
    u8 padFC[0xA70 - 0xFC];
    u32 flagsA70;
    u32 flagsA74;
    u8 padA78[0xA8C - 0xA78];
    u32 flagsA8C;
} GameFlags;

typedef struct {
    u8 pad0[0x7A8];
    u32 flags7A8;
    u8 pad7AC[0x111A - 0x7AC];
    s16 value111A;
} Player;


s32 fn_800D61AC(void);
void fn_800D5A94(void);
s32 fn_800D67D8(Sequence *);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
void fn_800E2A5C(s32);
void *memset();

#define GAME ((GameFlags *)lbl_803381B0)

/* Runs the sequence fn_800D67D8 is a step of; once fn_800D61AC returns a positive count it skips to state 5,
   and the last state clears the argument. */
void fn_800D5714(Sequence *seq) {
    Work *work = (Work *)((u8 *)lbl_803381B0 + 0xC20);
    Player *player = (Player *)&lbl_802C6280;

    if (seq->state91 != 0 && fn_800D61AC() > 0 && seq->state91 != 6) {
        seq->state91 = 5;
    }
    switch (seq->state91) {
    case 0:
        player->flags7A8 |= 0x10000010;
        player->value111A = 60;
        fn_800D5A94();
        seq->state91++;
        break;
    case 1:
        seq->handleB8 = fn_800E28FC(0x04000000, 0, 0x80, 5, 0);
        seq->countA2 = 10;
        seq->state91++;
        break;
    case 2:
        if (!(--seq->countA2 & 0x8000)) {
            break;
        }
        seq->countA2 = 60;
        seq->state91++;
        /* fall through */
    case 3:
        if (--seq->countA2 & 0x8000) {
            seq->state92 = 0;
            seq->state91++;
        }
        break;
    case 4:
        if (fn_800D67D8(seq) != 0) {
            seq->state91++;
        }
        break;
    case 5:
        GAME->valueF8 += work->value1A + work->value1C;
        GAME->flagsA8C |= 0x04000000;
        GAME->flagsA70 |= 0x400;
        GAME->flagsA74 &= ~0x04000000;
        fn_800E2A5C(seq->handleB8);
        fn_800E28FC(0x14000000, 0x80, 0, 10, 0);
        seq->state91++;
        break;
    case 6:
        memset(seq, 0, 0x120);
        break;
    }
}
