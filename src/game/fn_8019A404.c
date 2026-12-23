#include "game.h"

/* The entity fields this function uses. */
typedef struct {
    u8 pad0[0x8C];
    u32 flags8C;
    u8 pad90[0x2C4 - 0x90];
    u32 flags2C4;
    u8 pad2C8[0x774 - 0x2C8];
    GameWorldObject *object774;
} Actor;
#define PLAYER ((Actor *)&lbl_802C6280)

/* The controller's fields this function uses. */
typedef struct {
    u8 pad0[0x91];
    u8 state91;
    u8 pad92[0xD8 - 0x92];
    Actor *actorsD8[4];
    u8 padE8[0x158 - 0xE8];
    s32 object158;
    u8 pad15C[0x198 - 0x15C];
    s32 slot198;
} Ctl;

/* Words of Game that game.h does not name. */
typedef struct {
    Actor *actor0;
    u8 pad4[0xF4 - 0x4];
    u32 flagsF4;
    u8 padF8[0x104 - 0xF8];
    u32 flags104;
    u8 pad108[0xA88 - 0x108];
    u32 flagsA88;
    u8 padA8C[0xDF20 - 0xA8C];
    u32 flagsDF20;
    u8 padDF24[0x4C2E0 - 0xDF24];
    u32 active4C2E0[1]; /* one bit per world object */
} GameWords;
#define GAME lbl_803381B0
#define GW ((GameWords *)lbl_803381B0)

void fn_80003568(void);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
void fn_8012A0E4(s32, s32);
void fn_8012A1C0(s32);
s32 fn_8012A200(s32);
void fn_8018A744(Ctl *, s32);
void fn_8019A968(void);
void fn_8019CAC0(s32);
void fn_8019CF9C(Ctl *);

/* A two-state step keyed on state91. 0: clears bit 0x40000 of the active world objects (except type 0x11D), the
   player, Game's actor0 and the entities in actorsD8, changes Game's flag words and passes index 0 to
   fn_8012A1C0. 1: waits for fn_8012A200, then calls fn_8012A0E4 and fn_8019CF9C. */
void fn_8019A404(Ctl *e) {
    Actor *player = PLAYER;
    u32 *active = GW->active4C2E0;
    s16 i;

    switch (e->state91) {
    case 0:
        for (i = 0; i < GAME->worldObjectCount; i++) {
            if ((active[i >> 5] >> (i & 31)) & 1) {
                GameWorldObject *o = &GAME->worldObjects[i];
                if (o->type222 != 0x11D) {
                    o->value22C &= ~0x40000;
                }
            }
        }
        fn_8019A968();
        GW->flags104 |= 0x04000000;
        GAME->flagsA98 &= ~0x200000;
        GAME->flagsA98 &= ~0x300;
        e->slot198 = fn_800E28FC(0x04000000, 0xFF, 0, 10, 0);
        fn_8019CAC0(e->object158);
        GW->flagsA88 |= 0x200000;
        GAME->value52478 = 1.0f;
        player->flags2C4 &= ~0x40000;
        GW->actor0->flags2C4 &= ~0x40000;
        player->object774->flagsD0 &= ~0x1000;
        for (i = 0; i < 4; i++) {
            Actor *a = e->actorsD8[i];
            if (a != NULL && (a->flags8C & 1)) {
                a->flags2C4 &= ~0x40000;
                if (a->object774 != NULL) {
                    a->object774->flagsD0 &= ~0x1000;
                }
            }
        }
        GW->flagsF4 |= 0x60;
        fn_80003568();
        GAME->flagsA70 &= ~0x10;
        GAME->flagsA70 &= ~0x100;
        GAME->flagsA8C &= ~0x20000;
        GAME->flagsA8C &= ~0x100000;
        fn_8018A744(e, 0);
        GW->flagsDF20 |= 6;
        fn_8012A1C0(0);
        e->state91++;
        /* fall through */
    case 1:
        if (fn_8012A200(0) != 0) {
            fn_8012A0E4(0, 0);
            fn_8019CF9C(e);
        }
        break;
    }
}
