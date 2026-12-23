#include "game.h"

typedef struct StageCtl {
    u8 pad0[0x92];
    u8 state92;
} StageCtl;

/* fn_801915AC.c names the other fields. */
typedef struct StageEntry {
    u8 pad0[0x10];
    s32 value10;
} StageEntry;

/* The word at 0xC8C of Game. game.h names only its first byte, modeC8C, read here as signed (stage). */
typedef struct GameWords {
    u8 pad0[0xC8C];
    union {
        u32 word;     /* stage << 24 | area << 16 */
        s8 stage;
    } stageC8C;
} GameWords;
#define GAME_WORDS ((GameWords *)lbl_803381B0)

extern StageEntry lbl_8024A1C8[];

void fn_8009FEC0(s16, s16, s32);
void fn_800A0094(s32, s32);
void fn_8012A0E4(s32, s32);
void fn_8012A1C0(s32);
s32 fn_8012A200(s32);
void fn_8012A478(void);
s32 fn_8012A4B0(void);
void fn_8018A344(s32, s32);
void fn_8018A744(void *, s32);

/* State 0 (state92) makes the calls the current stage needs and sets the bits 0x88 of the Game's flagsA70; state 1
   waits until fn_8012A4B0 and fn_8012A200 no longer return 0. Value 1 in `flags` leaves out the pair fn_8012A1C0 and
   fn_8012A200, value 2 the pair fn_8012A478 and fn_8012A4B0. Returns 1 when state 1 is over, else 0. */
s32 fn_80190FA4(StageCtl *e, s32 type, s32 flags) {
    StageEntry *entry = &lbl_8024A1C8[GAME_WORDS->stageC8C.stage];

    switch (e->state92) {
    case 0:
        if (type != 0xFF) {
            fn_8018A744(e, 4);
        }
        fn_8018A344(2, 3);
        fn_800A0094(0x141, 6);
        if ((GAME_WORDS->stageC8C.word & 0xFFFF0000) == 0x05050000) {
            fn_8009FEC0(0x6D, 4, 6);
            fn_8009FEC0(0x6E, 4, 6);
            fn_8009FEC0(0x6F, 4, 6);
            fn_8009FEC0(0x70, 4, 6);
            fn_8009FEC0(0x71, 4, 6);
            fn_8009FEC0(0x72, 4, 6);
            fn_8009FEC0(0x78, 4, 6);
            fn_8009FEC0(0x79, 4, 6);
        }
        if ((GAME_WORDS->stageC8C.word & 0xFFFF0000) == 0x03040000) {
            fn_8009FEC0(0x79, 3, 6);
            fn_8009FEC0(0x6B, 4, 6);
        }
        if ((GAME_WORDS->stageC8C.word & 0xFFFF0000) == 0x06010000) {
            fn_8009FEC0(0xCF, 3, 2);
            fn_8009FEC0(0xF9, 3, 2);
            fn_8009FEC0(0x7C, 4, 6);
        }
        lbl_803381B0->flagsA70 |= 0x88;
        if (!(flags & 1)) {
            fn_8012A1C0(0);
        }
        if (!(flags & 2)) {
            fn_8012A478();
        }
        e->state92++;
        break;
    case 1:
        if (!(flags & 2) && fn_8012A4B0() == 0) {
            break;
        }
        if (!(flags & 1) && fn_8012A200(0) == 0) {
            break;
        }
        if (entry->value10 != 0) {
            fn_8012A0E4(0, entry->value10);
        }
        return 1;
    }
    return 0;
}
