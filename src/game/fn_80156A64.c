#include "game.h"

GameEntity *fn_800F4A14(s32, s32);
void fn_8018B180(s32, s32);

/* Compares the player's z with that of the entity fn_800F4A14(0x42, 0xC) returns and sets its state91 from the result;
 * then calls fn_8018B180 if the flag numbered state95 + 5 is set in the words that start at flagsA90. */
void fn_80156A64(void)
{
    GameEntity *entity = fn_800F4A14(0x42, 0xC);
    u32 *flags;
    u32 bit;
    GameEntity *player = &lbl_802C6280;

    if (entity != NULL) {
        if (player->position184.z > entity->position184.z) {
            entity->state91 = 1;
        }
        if (player->position184.z < entity->position184.z - 50.0f) {
            entity->state91 = 4;
        }
        bit = entity->state95 + 5;
        flags = &lbl_803381B0->flagsA90;
        if (flags[bit >> 5] & (0x80000000 >> (bit & 31))) {
            fn_8018B180(0x3FF, 1);
        }
    }
}
