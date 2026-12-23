#include "game.h"
#include "game_entity.h"

typedef struct {
    u8 pad0[0x90];
    u8 state;
} StageCtl;

GameEntity *fn_8011C894(s32);
void fn_8015E410(GameVec3 *);

/* State 0 sets up the objects fn_8011C894 returns for four ids and clears the top two
   bits of flagsA90; state 1 calls fn_8015E410 for two fixed positions once per frame-counter period. */
void fn_8015DE80(StageCtl *e) {
    GameVec3 pos;
    GameEntity *first;
    GameEntity *second;

    if (lbl_803381B0->flagsA90 & 0x20000000) {
        return;
    }
    switch (e->state) {
    case 0:
        first = fn_8011C894(1);
        second = fn_8011C894(0x1AF);
        if (first != NULL) {
            first->flags8C &= ~4;
            first->flags7A8 &= ~0x40;
        }
        if (second != NULL) {
            second->flags8C &= ~4;
            second->flags7A8 &= ~0x40;
        }
        first = fn_8011C894(0x18E);
        second = fn_8011C894(0x18F);
        if (first != NULL) {
            first->target7B8.y = 180.0f;
        }
        if (second != NULL) {
            second->target7B8.y = 180.0f;
        }
        lbl_803381B0->flagsA90 &= 0x3FFFFFFF;
        e->state++;
        break;
    case 1:
        if (lbl_803381B0->frameCount % (u32)(10.0f / lbl_803381B0->value52478) == 0) {
            pos.x = 600.0f;
            pos.y = -50.0f;
            pos.z = 1300.0f;
            fn_8015E410(&pos);
            pos.x = 1600.0f;
            pos.y = -50.0f;
            pos.z = 1300.0f;
            fn_8015E410(&pos);
        }
        break;
    }
}
