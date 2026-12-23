#include "game.h"

GameEntity *fn_8009F8A4(s32, s32);
void fn_800D7704(GameVec3, GameVec3, s32, s32);
void fn_8018A744(void *, s32);
void fn_8019CF9C(void *);
void fn_8019D768(GameVec3, GameVec3 *);

/* The fields of the game work area this function uses. */
typedef struct GameView {
    u8 pad0[0x118];
    u32 flags118;
    u8 pad11C[0xC5C - 0x11C];
    u32 flagsC5C;
    u8 padC60[0xC78 - 0xC60];
    GameEntity *entityListC78;
} GameView;

#define GAME ((GameView *)lbl_803381B0)
#define LINK250(entity) ((GameEntity *)(entity)->unk250)

/* Two steps, counted by state91. Step 0 flags the listed entities whose state94 is 0 and passes two points, taken
   from the objects the two entities with id 0x27 link to, to fn_800D7704. Step 1 counts the listed entities whose
   state94 is 0 and that lack flag 0x200, sets flags on those whose fn_8019D768 result has an x outside -30..542, and
   calls fn_8019CF9C once none is left. As in the original, a point is left unset if its entity is not found. */
void fn_801414D4(GameEntity *c) {
    s8 count = 0;
    GameEntity *entity;
    GameVec3 screen;
    GameVec3 from;
    GameVec3 to;

    switch (c->state91) {
    case 0:
        fn_8018A744(c, 1);
        for (entity = GAME->entityListC78; entity != NULL; entity = entity->next784) {
            if (entity->state94 == 0) {
                entity->flags8C |= 0x2000;
            }
        }
        GAME->flags118 |= 0x4000;
        GAME->flagsC5C |= 0x2000000;
        entity = fn_8009F8A4(0x27, 0);
        if (entity != NULL) {
            from = LINK250(entity)->position184;
            from.z -= 200.0f;
        }
        entity = fn_8009F8A4(0x27, 1);
        if (entity != NULL) {
            to = LINK250(entity)->position184;
            to.z += 200.0f;
        }
        fn_800D7704(from, to, 1, 1);
        c->state91++;
        /* fall through */
    case 1:
        for (entity = GAME->entityListC78; entity != NULL; entity = entity->next784) {
            if (entity->state94 == 0 && !(entity->flags790 & 0x200)) {
                fn_8019D768(entity->vector19C, &screen);
                if (screen.x > 542.0f || screen.x < -30.0f) {
                    entity->flags7A8 |= 0x80000000;
                    entity->flags790 &= ~1;
                }
                count++;
            }
        }
        if (count == 0) {
            fn_8019CF9C(c);
        }
        break;
    }
}
