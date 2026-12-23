#include "game.h"
#include "game_entity.h"

f32 fn_8019D6A4(void);
int fn_800A42C4(GameEntity* entity, u32 a, int b, u32 flags, int c);
GameEntity* fn_8009F910(GameEntity* entity);
void fn_800FE8C0(GameEntity* entity, int a, int b);
int fn_800E36CC(GameEntity* entity);

/* Waits for the partner, then picks a joint attack (in sequence with a partner, at random alone) */
void fn_8003CEB8(GameEntity* entity) {
    f32 r = fn_8019D6A4();
    GameEntity* partner;

    switch (entity->state92) {
    case 0:
        fn_800A42C4(entity, 0x80000000, 0, 1, 0xA);
        entity->flagsA14 &= ~0x800;
        entity->state92++;
    case 1:
        partner = fn_8009F910(entity);
        if (partner == NULL || !(partner->flagsA14 & 0x800)) {
            entity->state92++;
        }
        break;
    case 2:
        partner = fn_8009F910(entity);
        if (partner != NULL && (*(u32*)&partner->kind90 & 0xFFFF0000) == 0x01120000) {
            if (entity->value1042 == 0) {
                switch (entity->index9C0) {
                case 0:
                    entity->flagsA14 |= 0x01200000;
                    partner->flagsA14 |= 0x01200000;
                    entity->index9C0++;
                    break;
                case 1:
                    entity->flagsA14 |= 0x02000000;
                    partner->flagsA14 |= 0x02000000;
                    entity->index9C0++;
                    break;
                case 2:
                    entity->flagsA14 |= 0x04000000;
                    partner->flagsA14 |= 0x04000000;
                    entity->index9C0 = 0;
                    break;
                }
            } else {
                switch (entity->index9C0) {
                case 0:
                    entity->flagsA14 |= 0x00800000;
                    partner->flagsA14 |= 0x00800000;
                    entity->index9C0++;
                    break;
                case 1:
                    entity->flagsA14 |= 0x01200000;
                    partner->flagsA14 |= 0x00800000;
                    entity->index9C0++;
                    break;
                case 2:
                    entity->flagsA14 |= 0x00800000;
                    partner->flagsA14 |= 0x02000000;
                    entity->index9C0 = 0;
                    break;
                }
            }
            entity->flagsA14 &= ~0x3800;
            partner->flagsA14 &= ~0x3800;
            fn_800FE8C0(entity, 1, 0xE);
            fn_800FE8C0(partner, 1, 0xE);
            return;
        }
        if (r < 0.2f) {
            fn_800FE8C0(entity, 1, 7);
        } else if (r < 0.4f) {
            fn_800FE8C0(entity, 1, 0xA);
        } else if (r < 0.6f) {
            fn_800FE8C0(entity, 1, 2);
        } else if (r <= 1.0f) {
            if (r <= 0.7f) {
                entity->flagsA14 |= 0x00800000;
            } else if (r <= 0.9f) {
                entity->flagsA14 |= 0x02000000;
            } else {
                entity->flagsA14 |= 0x01000000;
            }
            fn_800FE8C0(entity, 1, 0xE);
        }
        break;
    }
    fn_800E36CC(entity);
}
