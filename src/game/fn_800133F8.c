#include "game.h"
#include "game_entity.h"

void fn_80013018(GameEntity* entity);
void fn_800FE8D8(GameEntity* entity, int a, int b, int c, int d);
void fn_800FE8C0(GameEntity* entity, int a, int b);
u32 fn_8019D630(void);
f32 fn_8019D704(void);

/* Picks the next action by enemy type; the wait before it grows with the player's counter */
void fn_800133F8(GameEntity* entity, int flag) {
    GameEntity* player = &lbl_802C6280;
    u32 r;

    if (entity->state94 == 0xF) {
        entity->value7C4 = (int)(player->count28E6 / 8 * 4) + 3.0f;
    } else if (entity->state94 == 0x4C) {
        entity->value7C4 = (int)(player->count28E6 * 10) + 50.0f;
    } else {
        entity->value7C4 = (int)(player->count28E6 * 25) + 30.0f;
    }
    player->count28E6++;
    if (entity->state94 == 0xF) {
        fn_80013018(entity);
    } else if (entity->state94 == 0x81) {
        if (entity->value7CC >= 2.0f) {
            entity->value7CC = 0.0f;
            fn_800FE8D8(entity, 1, 0xE, 0, 1);
        } else if (entity->value7D1 > 5) {
            entity->value7D1 = 0;
            if (fn_8019D630() & 1) {
                fn_800FE8D8(entity, 1, 0xE, 2, 0);
            } else {
                fn_800FE8D8(entity, 1, 0xD, 2, 0);
            }
        } else if (entity->flag7D0 > 1) {
            if (entity->state1041 == 1) {
                fn_800FE8C0(entity, 1, 0xE);
            } else {
                fn_800FE8C0(entity, 1, 0xD);
            }
        } else if (fn_8019D630() & 1) {
            fn_800FE8C0(entity, 1, 0x10);
        } else {
            fn_800FE8C0(entity, 1, 2);
        }
    } else if (entity->state94 == 8) {
        fn_800FE8C0(entity, 1, 2);
    } else if (entity->state94 == 9) {
        fn_800FE8C0(entity, 1, 2);
    } else if (entity->state94 == 0x14) {
        r = fn_8019D630();
        entity->value7C4 = fn_8019D704() * 30.0f + 70.0f;
        switch (entity->state95) {
        case 0:
            if (entity->value7DA != 0) {
                entity->value7DA = 0;
                fn_800FE8C0(entity, 1, 0x22);
            }
            if ((r &= 3) == 2) {
                fn_800FE8C0(entity, 1, 0x25);
            } else {
                fn_800FE8C0(entity, 1, 0x20);
            }
            break;
        case 1:
            if (r & 1) {
                fn_800FE8C0(entity, 1, 0x20);
            } else {
                fn_800FE8C0(entity, 1, 0x1C);
            }
            break;
        case 2:
            lbl_803381B0->flagsA8C |= 0x100;
            if (r & 0x80) {
                fn_800FE8C0(entity, 1, 0x25);
            } else if (r & 1) {
                fn_800FE8C0(entity, 1, 0x22);
            } else {
                fn_800FE8C0(entity, 1, 0x20);
            }
            break;
        case 3:
            if (entity->value7DA != 0) {
                if (r & 1) {
                    fn_800FE8C0(entity, 1, 0xD);
                } else {
                    fn_800FE8C0(entity, 1, 0xE);
                }
            } else {
                fn_800FE8C0(entity, 1, 0x20);
            }
            break;
        case 4:
            if (r & 0x80) {
                if (fn_8019D630() & 1) {
                    fn_800FE8C0(entity, 1, 0x20);
                } else {
                    fn_800FE8C0(entity, 1, 0x1C);
                }
            } else if (r & 1) {
                if (fn_8019D630() & 1) {
                    fn_800FE8C0(entity, 1, 0xD);
                } else {
                    fn_800FE8C0(entity, 1, 0x10);
                }
            } else if (fn_8019D630() & 1) {
                fn_800FE8C0(entity, 1, 0xE);
            } else {
                fn_800FE8C0(entity, 1, 0x10);
            }
            break;
        }
    } else if (entity->state94 == 0x4C) {
        if (entity->state95 == 0 && entity->flag7D0 <= 4) {
            fn_800FE8C0(entity, 1, 0x1C);
        } else {
            fn_800FE8C0(entity, 1, 0x1D);
        }
    } else if (flag != 0) {
        if (entity->state95 == 2) {
            fn_800FE8C0(entity, 1, 0x1A);
        } else {
            fn_800FE8C0(entity, 1, 2);
        }
    } else if (entity->state95 == 2) {
        fn_800FE8C0(entity, 1, 0x1A);
    } else {
        fn_800FE8C0(entity, 1, 2);
    }
}
