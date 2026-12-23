#include "game.h"
#include "game_entity.h"

/* The part of Game that game.h leaves unnamed at 0x1B10. */
typedef struct GameValues {
    u8 pad0[0x1B10];
    f32 value1B10;
} GameValues;

#define GAME_VALUES ((GameValues *)lbl_803381B0)

void fn_80003480(void);
void fn_800050EC(s32, s32, s32);
void fn_80005108(s32, s32);
s32 fn_80005378(s32, s32, f32);
void fn_800F206C(void *thing);
void fn_800F2104(GameEntity *entity);
s32 fn_80129D10(s32, s32);

/* With bit 0x40000000 of flagsA90 set the entity goes up to 300 above angle7B0, with 0x10000000 down to it, at twice
 * and four times value52484. index9C and value9E remember that the calls for the upper and lower end were made. active is
 * only ever set to 0, so of the part below only the else branch runs. */
void fn_800F1E68(GameEntity *entity)
{
    GameEntity *player = &lbl_802C6280;
    s32 active = 0;
    f32 step = lbl_803381B0->value52484;

    if (lbl_803381B0->flagsA90 & 0x40000000) {
        entity->value9E = 0;
        if (entity->transform.position.y > entity->angle7B0 + 300.0f) {
            if (entity->index9C == 0) {
                fn_80129D10(1, 0x1E);
                entity->index9C = 1;
            }
        } else {
            fn_80005378(2, 2, 10.0f);
            entity->transform.position.y += step * 2.0f;
        }
        active = 0;
    } else if (lbl_803381B0->flagsA90 & 0x10000000) {
        entity->index9C = 0;
        if (entity->transform.position.y <= entity->angle7B0) {
            if (entity->value9E == 0) {
                fn_800F206C(entity);
                fn_80005378(2, 0xF, 20.0f);
                fn_80129D10(1, 0x1D);
                entity->value9E = 1;
            }
        } else {
            entity->transform.position.y -= step * 4.0f;
        }
        active = 0;
    }

    if (active != 0) {
        if (!(lbl_803381B0->flagsA70 & 0x8000000)) {
            if (player->angle2EC == 0.0f && !(lbl_803381B0->flagsAA4 & 0x40000000)) {
                fn_80003480();
                fn_800050EC(0, 2, 1);
                GAME_VALUES->value1B10 = 3.72f;
                entity->countA2 = 1;
            } else if (entity->countA2 != 0) {
                fn_80003480();
                fn_80005108(0, 1);
                entity->countA2 = 0;
            }
        }
    } else if (entity->countA2 != 0) {
        fn_80003480();
        fn_80005108(0, 1);
        entity->countA2 = 0;
    }
    fn_800F2104(entity);
}
