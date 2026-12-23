#include "game.h"
#include "game_entity.h"

int fn_800E36CC(GameEntity *entity);
int fn_80129E1C(GameEntity *entity, int value, int b);
void fn_80079F74(GameEntity *entity, s32 kind);
void fn_8007A5B0(GameEntity *entity, s32 kind);

/* Moves value7CC and value7C8 step by step towards targets chosen by the game flags and valueA4,
   calls fn_80129E1C each time value7C4 reaches a limit, then calls fn_80079F74 for kinds 2 to 5,
   and fn_8007A5B0 for the same kinds whenever timerAC or timerB0 reaches its limit. */
void fn_8007A898(GameEntity *entity)
{
    f32 step = lbl_803381B0->value52484;

    switch (entity->state92) {
    case 0:
        entity->state92 = 1;
        /* fall through */
    case 1:
        fn_800E36CC(entity);
        if (entity->countA2 == 0) {
            if (entity->countA0 > 1) {
                entity->countA2 = 1;
                entity->flags8C &= ~0x2000;
            }
            entity->countA0++;
        }
        if ((lbl_803381B0->flagsAA4 & 0x40000000) && lbl_803381B0->value52453 != 0) {
            if (lbl_803381B0->flagsAA4 & 0x20000000) {
                entity->value7C4 = 180.0f;
            }
            entity->value7C4 += 1.0f;
            if (entity->value7C4 >= 180.0f) {
                fn_80129E1C(entity, 2, 0);
                entity->value7C4 = 0.0f;
            }
            if (entity->value7CC < 5.5f) {
                entity->value7CC += 0.06f;
                if (entity->value7CC > 5.5f) {
                    entity->value7CC = 5.5f;
                }
            } else if (entity->value7CC > 5.5f) {
                entity->value7CC -= 0.06f;
                if (entity->value7CC < 5.5f) {
                    entity->value7CC = 5.5f;
                }
            }
            entity->value7C8 += 0.2f;
            if (entity->value7C8 > 50.0f) {
                entity->value7C8 = 50.0f;
            }
            entity->valueA4 = 0.0f;
        } else {
            if (entity->valueA4 >= 480.0f) {
                entity->valueA4 = 0.0f;
            }
            if (entity->valueA4 <= 300.0f) {
                entity->value7C4 += step;
                if (entity->value7C4 >= 75.0f) {
                    fn_80129E1C(entity, 0, 0);
                    entity->value7C4 = 0.0f;
                }
                if (entity->value7CC < 0.5f) {
                    entity->value7CC += 0.03f;
                    if (entity->value7CC > 0.5f) {
                        entity->value7CC = 0.5f;
                    }
                } else if (entity->value7CC > 0.5f) {
                    entity->value7CC -= 0.03f;
                    if (entity->value7CC < 0.5f) {
                        entity->value7CC = 0.5f;
                    }
                }
                entity->value7C8 -= 0.5f;
                if (entity->value7C8 < -20.0f) {
                    entity->value7C8 = -20.0f;
                }
            } else if (entity->valueA4 <= 480.0f) {
                entity->value7C4 += step;
                if (entity->value7C4 >= 150.0f) {
                    fn_80129E1C(entity, 1, 0);
                    entity->value7C4 = 0.0f;
                }
                if (entity->value7CC < 2.8f) {
                    entity->value7CC += 0.06f;
                    if (entity->value7CC > 2.8f) {
                        entity->value7CC = 2.8f;
                    }
                } else if (entity->value7CC > 2.8f) {
                    entity->value7CC -= 0.06f;
                    if (entity->value7CC < 2.8f) {
                        entity->value7CC = 2.8f;
                    }
                }
                entity->value7C8 += 0.2f;
                if (entity->value7C8 > 50.0f) {
                    entity->value7C8 = 50.0f;
                }
            } else {
                entity->value7C8 = -20.0f;
            }
        }
        fn_80079F74(entity, 2);
        fn_80079F74(entity, 4);
        fn_80079F74(entity, 3);
        fn_80079F74(entity, 5);
        entity->timerAC += step;
        if (entity->timerAC >= 10.0f) {
            entity->timerAC = 0.0f;
            fn_8007A5B0(entity, 2);
            fn_8007A5B0(entity, 3);
            fn_8007A5B0(entity, 4);
            fn_8007A5B0(entity, 5);
        }
        entity->timerB0 += step;
        if (entity->timerB0 >= 18.0f) {
            entity->timerB0 = 0.0f;
            fn_8007A5B0(entity, 2);
            fn_8007A5B0(entity, 3);
            fn_8007A5B0(entity, 4);
            fn_8007A5B0(entity, 5);
        }
        break;
    }
}
