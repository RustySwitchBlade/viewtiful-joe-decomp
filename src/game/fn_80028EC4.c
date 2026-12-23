#include "game_entity.h"

f32 fn_8019D6A4(void);
f32 fn_80032DE0(GameEntity* entity);
void fn_800FE8C0(GameEntity* entity, int a, int b);
int fn_800A1C74(int a, int b, int c);
int fn_8002DCF4(GameEntity* entity);

/* Picks the next attack from distance, zones and a random roll; returns 0 if blocked */
int fn_80028EC4(GameEntity* entity) {
    f32 roll = fn_8019D6A4();
    int playerZone;
    int zone;

    if (fn_80032DE0(entity) < 250.0f) {
        if (entity->transform.position.y - lbl_802C6280.transform.position.y < 50.0f) {
            if (roll >= 0.0f && roll < 0.5f) {
                fn_800FE8C0(entity, 1, 0xE);
            } else if (roll >= 0.5f && roll <= 1.0f) {
                fn_800FE8C0(entity, 1, 8);
            }
        } else {
            fn_800FE8C0(entity, 1, 0xC);
        }
        return 1;
    }
    if (fn_800A1C74(0, 0xA4, 1) == 0) {
        *(u32*)&entity->valueA1C &= ~1;
    }
    if (*(u32*)&entity->valueA1C & 1) {
        return 0;
    }
    playerZone = fn_8002DCF4(&lbl_802C6280);
    zone = fn_8002DCF4(entity);
    if (fn_80032DE0(entity) < 500.0f) {
        fn_800FE8C0(entity, 1, 6);
        return 1;
    }
    if (playerZone != zone) {
        if ((playerZone == 0 || playerZone == 2) && entity->link106C == NULL) {
            if (entity->flagsA24 & 8) {
                entity->flagsA24 &= ~8;
                fn_800FE8C0(entity, 1, 0xD);
            } else {
                entity->flagsA24 |= 8;
                fn_800FE8C0(entity, 1, 0x16);
            }
        }
        if (roll >= 0.0f && roll < 0.5f) {
            goto close;
        }
        if (roll >= 0.5f && roll <= 1.0f) {
            fn_800FE8C0(entity, 1, 5);
        }
    } else if (roll >= 0.0f && roll < 0.3f) {
    close:
        fn_800FE8C0(entity, 1, 0xA);
    } else if (roll >= 0.3f && roll < 0.6f) {
        fn_800FE8C0(entity, 1, 4);
    } else if (roll >= 0.6f && roll <= 1.0f) {
        fn_800FE8C0(entity, 1, 5);
    }
    return 1;
}
