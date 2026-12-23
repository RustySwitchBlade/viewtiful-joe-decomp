/* fn_8018A344: stops the controller motor, clears the VFX power in effect, fills the VFX gauge to
   its length unless Game flag 0x4000 is set, resets a set of player and game fields and clears
   bits 0x260 of the controller words. Modes 1 and 2 are passed on to fn_8018A634, mode 3 sets
   one flag in the player and one in Game; option 3 sets two more Game flags and calls
   fn_800A0094. */
#include "game.h"

/* The object at the player's 0x108C. */
typedef struct {
    u8 pad0[0xA4];
    u8 valueA4;
    u8 padA5[0xC9 - 0xA5];
    u8 valueC9;
} Object;

/* The player fields this function touches. */
typedef struct {
    u8 pad0[0x7A8];
    u32 flags7A8;
    u8 pad7AC[0x7FC - 0x7AC];
    void *handle7FC;
    u8 pad800[0x830 - 0x800];
    u8 state830;
    u8 pad831[0x108C - 0x831];
    Object *object108C;
    u8 pad1090[0x110C - 0x1090];
    s32 value110C;
    u8 pad1110[0x111A - 0x1110];
    s16 value111A;
    u8 pad111C[0x112A - 0x111C];
    s16 vfxReserve;
} Player;

/* The words of Game this function touches, by offset; game.h names only some of them. */
typedef struct {
    u8 pad0[0xE0];
    s16 vfxGauge;
    s16 vfxGaugeLength;
    s16 valueE4;
    s16 valueE6;
    u8 padE8[0xF4 - 0xE8];
    s32 flagsF4;
    u8 padF8[0xA70 - 0xF8];
    u32 flagsA70;
    u32 flagsA74;
    u8 padA78[0xA80 - 0xA78];
    u32 flagsA80;
    u8 padA84[0xC8C - 0xA84];
    u8 modeC8C;
    u8 areaC8D;
    u8 padC8E[0x1EFC - 0xC8E];
    s16 value1EFC;
    u8 pad1EFE[0x5242C - 0x1EFE];
    s32 value5242C;
    u8 pad52430[0x5244E - 0x52430];
    u8 mode5244E;
} GameWords;
#define GAME ((GameWords *)lbl_803381B0)
#define PLAYER ((Player *)&lbl_802C6280)

/* Controller input words. */
typedef struct {
    u8 pad0[3];
    s8 substickY;
    u8 triggerLeft;
    u8 triggerRight;
    u8 pad6;
    u8 analogB;
    u8 pad8[0x10 - 0x8];
    u32 previous;
    u32 held;
    u32 pressed;
    u32 released;
    u32 repeat;
} PadState;
extern PadState lbl_8026E940;

void PADControlMotor(s32, u32);
void fn_800D7464(void);
void fn_800FC5E0(s32);
void fn_800050EC(s32, s32, s32);
void fn_80003480(void);
void fn_800E0744(s32);
void fn_801A936C(void);
void fn_80003568(void);
void fn_801208B0(void *);
void fn_800FD890(Player *);
void fn_8018DD1C(Player *);
void fn_800F93F8(s32);
s32 fn_800C3358(void *, s32);
void fn_8010F614(Player *, s32, s32, s32);
void fn_801899D0(void);
void fn_8018A634(Player *, s32);
void fn_8009FC80(void);
void fn_8009FF1C(void);
void fn_800A0094(s32, s32);

void fn_8018A344(s32 mode, s32 option)
{
    Player *player = PLAYER;
    PadState *pad = &lbl_8026E940;
    u32 held, previous, released, repeat;

    GAME->value5242C = 0;
    PADControlMotor(0, 0);
    fn_800D7464();
    fn_800FC5E0(1);
    GAME->flagsA70 |= 0x8000000;
    if (!(GAME->flagsA70 & 0x40)) {
        fn_800050EC(0, 3, 1);
        fn_80003480();
    }
    fn_800E0744(0);
    fn_801A936C();
    fn_80003568();
    player->value110C = 0;
    fn_801208B0(player->handle7FC);
    player->handle7FC = NULL;
    fn_800FD890(player);
    fn_8018DD1C(player);
    if (player->state830 == 0x80) {
        GAME->flagsA74 |= 0x800000;
        GAME->value1EFC = player->value111A;
    }
    if (!(GAME->flagsA70 & 0x4000)) {
        GAME->vfxGauge = GAME->vfxGaugeLength;
        if (GAME->vfxGauge + player->vfxReserve > 1499) {
            player->vfxReserve = 1500 - GAME->vfxGauge;
        }
        if (player->vfxReserve < 0) {
            player->vfxReserve = 0;
        }
    }
    if (GAME->valueE4 <= 0 && (GAME->flagsF4 & 0x4000)) {
        Object *object;

        GAME->flagsF4 &= ~0x4000;
        if (GAME->valueE4 < 0) {
            GAME->valueE4 = 0;
        }
        while (GAME->valueE4 < GAME->valueE6) {
            fn_800F93F8(1);
        }
        object = player->object108C;
        if (object && fn_800C3358(object, 0x4B)) {
            object->valueC9 = 1;
            object->valueA4 = 1;
        }
        player->object108C = NULL;
    }
    if (GAME->modeC8C != 2 || GAME->areaC8D != 0) {
        fn_8010F614(player, 0, 0, 0);
    }
    fn_801899D0();
    if (mode == 2) {
        fn_8018A634(player, 2);
    }
    if (mode == 1) {
        fn_8018A634(player, 1);
    }
    if (mode == 3) {
        PLAYER->flags7A8 |= 0x20;
        GAME->flagsA80 |= 0x2000000;
    }
    fn_8009FC80();
    fn_8009FF1C();
    if (option == 3) {
        GAME->flagsA70 |= 0x88;
        fn_800A0094(0xE, 6);
    }
    /* In the second pass (bit 0x200) pressed is written before the other four words; the locals hold those back. */
    pad->held &= ~0x60;
    pad->previous &= ~0x60;
    pad->released &= ~0x60;
    pad->repeat &= ~0x60;
    pad->pressed &= ~0x60;
    held = pad->held & ~0x200;
    previous = pad->previous & ~0x200;
    released = pad->released & ~0x200;
    repeat = pad->repeat & ~0x200;
    pad->pressed &= ~0x200;
    pad->held = held;
    pad->previous = previous;
    pad->released = released;
    pad->repeat = repeat;
    pad->triggerLeft = 0;
    pad->analogB = 0;
    pad->substickY = 0;
    pad->triggerRight = 0;
    GAME->mode5244E = 0;
}
