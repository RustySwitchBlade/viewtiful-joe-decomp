#include "game.h"

typedef struct SetupSource {
    u8 pad0[0xC];
    u32 valueC;
} SetupSource;

typedef struct SetupOverlay {
    u32 flags;
} SetupOverlay;

/* The work area again, with the fields this function touches. */
typedef struct SetupWork {
    u8 pad0[0x5AC];
    SetupSource *source5AC;
    u8 pad5B0[0xA70 - 0x5B0];
    u32 flagsA70;
    u32 flagsA74;
    u32 flagsA78;
    u32 flagsA7C;
    u32 flagsA80;
    u8 padA84[0xA8C - 0xA84];
    u32 flagsA8C;
    u8 padA90[0xA98 - 0xA90];
    u32 flagsA98;
    u8 padA9C[0xAA4 - 0xA9C];
    u32 flagsAA4;
    u8 padAA8[0xC8C - 0xAA8];
    u8 modeC8C;
    u8 modeC8D;
    u8 padC8E[0x1EFC - 0xC8E];
    s16 value1EFC;
    u8 pad1EFE[0xDF20 - 0x1EFE];
    SetupOverlay overlayDF20;
    u8 padDF24[0x52478 - 0xDF24];
    f32 value52478;
    u8 pad5247C[0x52488 - 0x5247C];
    void *object52488;
} SetupWork;

typedef struct SetupPlayer {
    u8 pad0[0x84];
    void *model84;
    u8 pad88[0x90 - 0x88];
    u8 kind90;
    u8 pad91[0x168 - 0x91];
    u32 value168;
    u8 pad16C[0x17C - 0x16C];
    s32 flags17C;
    u8 pad180[0x2CC - 0x180];
    void *part2CC;
    u8 pad2D0[0x7A8 - 0x2D0];
    u32 flags7A8;
    u8 pad7AC[0x111A - 0x7AC];
    s16 value111A;
} SetupPlayer;

#define WORK ((SetupWork *)lbl_803381B0)

void fn_8018AA64(void *, s32);
void fn_8018996C(void *, u32);
u8 *fn_8019D610(void *, s32);
void fn_801921D0(void);
void fn_800C562C(void);
void fn_8019CAC0(void *);
void fn_8012A620(void);
void fn_800FC5E0(s32);
void fn_8009FC80(void);
void fn_8009FF1C(void);
void fn_800E0744(s32);
void fn_8018A990(s32);
void fn_800D8618(void);

void fn_8018A744(s32 unused, s32 options) {
    SetupPlayer *player = (SetupPlayer *)&lbl_802C6280;
    SetupOverlay *overlay = &WORK->overlayDF20;
    s32 mode;

    if (WORK->flagsA70 & 0x8000) return;
    fn_8018AA64(player, player->kind90 == 6);
    fn_8018996C(player, 0xB);
    player->value168 = WORK->source5AC->valueC;
    WORK->flagsA80 &= ~0x00080000;
    WORK->flagsA80 &= ~0x02000000;
    if (WORK->flagsA74 & 0x00800000) {
        player->value111A = (f32)WORK->value1EFC + 60.0f;
        player->flags7A8 |= 0x10000000;
    }
    if (WORK->modeC8C != 2 && WORK->modeC8D == 0) {
        if (player->flags17C < 0) {
            player->flags17C &= ~0x00C00000;
            player->flags17C |= 0x01200000;
            player->flags17C &= ~0x00180000;
        } else {
            player->flags17C |= 0x00010000;
            player->flags17C &= ~0x0000C000;
            player->flags17C |= 0x00002000;
            player->flags17C &= ~0x00001800;
        }
    }
    player->part2CC = fn_8019D610(player->model84, 0) + 0xA0;
    fn_801921D0();
    fn_800C562C();
    fn_8019CAC0(WORK->object52488);
    WORK->object52488 = NULL;
    if (!(options & 4)) fn_8012A620();
    WORK->flagsA80 &= 0xFE183DBF;
    WORK->flagsA70 &= 0xF7F7D753;
    WORK->flagsA74 &= 0x3D7FFFFF;
    fn_800FC5E0(0);
    WORK->flagsA98 &= ~0x00000100;
    WORK->flagsA98 &= ~0x00C00000;
    overlay->flags &= ~1;
    WORK->value52478 = 1.0f;
    WORK->flagsA8C &= ~0x02000000;
    WORK->flagsA8C &= ~0x00010000;
    WORK->flagsAA4 &= ~0x40000000;
    fn_8009FC80();
    fn_8009FF1C();
    fn_800E0744(0);
    mode = 0;
    if (options & 1) mode = 1;
    if (options & 2) mode = 2;
    fn_8018A990(mode);
    fn_800D8618();
}
