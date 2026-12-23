#include "game.h"

void fn_80005108(s32, s32);
GameEntity *fn_800F4A14(s32, s32);
void fn_800F93A4(GameEntity *, s32, s32, s32, s32);
void fn_800FE8C0(void *, s32, s32);
void fn_8012A0E4(s32, s32);
void fn_8012A1C0(s32);
s32 fn_8012A200(s32);
void fn_8012A478(void);
void fn_801424B0(void *);
void fn_8014253C(void *);
void fn_801427D0(void *);
void fn_80142A3C(GameEntity *);
void fn_8018A744(void *, s32);
s32 fn_8018AC50(void *, GameVec3 *, GameVec3 *);
void fn_8018B180(s32, s32);
void fn_8019C7CC(void *);
void fn_8019CAC0(void *);
void fn_8019CF9C(void *);

extern void *lbl_80338238;

typedef struct {
    u32 flags;
    GameVec3 position;
} WorkDF20;

/* The fields of the game work area this function uses. */
typedef struct GameView {
    u8 pad0[0x118];
    u32 flags118;
    u8 pad11C[0xDF20 - 0x11C];
    WorkDF20 workDF20;
} GameView;

#define GAME ((GameView *)lbl_803381B0)

/* Steps state91 from 0 to 3. Step 1 runs the scripts fn_801424B0, fn_8014253C and fn_801427D0, and fn_80142A3C on the
   entity fn_800F4A14(0x26, 0) returns, until fn_8018AC50 returns nonzero; step 2 passes that entity to fn_8019C7CC and
   sets the player's state; step 3 calls fn_8019CF9C. */
void fn_801422E0(GameEntity *c) {
    GameEntity *player = &lbl_802C6280;
    GameVec3 target = {0.0f, 1288.0f, 2570.0f};
    WorkDF20 *work = &GAME->workDF20;
    GameEntity *entity;

    switch (c->state91) {
    case 0:
        c->state91++;
        break;
    case 1:
        if (fn_8018AC50(c, &target, NULL)) {
            c->state91 = 2;
            fn_8012A478();
        } else {
            fn_801424B0(c);
            fn_8014253C(c);
            fn_801427D0(c);
            entity = fn_800F4A14(0x26, 0);
            if (entity != NULL) {
                fn_80142A3C(entity);
            }
        }
        break;
    case 2:
        work->flags &= ~1;
        fn_8019CAC0(lbl_80338238);
        fn_8018A744(c, 4);
        entity = fn_800F4A14(0x26, 0);
        if (entity != NULL) {
            fn_8019C7CC(entity);
        }
        fn_800FE8C0(player, 1, 0xF);
        fn_800F93A4(player, 5, 0, 0, 0);
        fn_80005108(0, 1);
        fn_8018B180(2, 1);
        c->state91++;
        if (c->countA2 == 0) {
            fn_8012A1C0(0);
        }
        break;
    case 3:
        if (c->countA2 == 0) {
            if (!fn_8012A200(0)) {
                break;
            }
            fn_8012A0E4(0, 0);
        }
        GAME->flags118 |= 0x400;
        fn_8019CF9C(c);
        break;
    }
}
