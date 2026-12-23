#include "game.h"

/* The game's flag words at 0xA90, indexed by bit number. */
typedef struct {
    u8 pad0[0xA90];
    u32 flagsA90[2];
} FlagWords;

typedef struct {
    u8 pad0[0x105B];
    u8 bit105B;
} FlagEntity;

#define FLAGS ((FlagWords *)lbl_803381B0)
#define BIT_SET(array, n) ((array)[(n) >> 5] |= 0x80000000 >> ((n) & 31))
#define BIT_TEST(array, n) ((array)[(n) >> 5] & (0x80000000 >> ((n) & 31)))

/* Sets the entity's bit in the game's flag words. The entity is number `index` in a run of five consecutive bits;
   returns 1 if the other four are set too, else 0. */
int fn_800A0780(FlagEntity *entity, u32 index) {
    BIT_SET(FLAGS->flagsA90, entity->bit105B);
    switch (index) {
    case 0:
        if (BIT_TEST(FLAGS->flagsA90, entity->bit105B + 1) && BIT_TEST(FLAGS->flagsA90, entity->bit105B + 2) &&
            BIT_TEST(FLAGS->flagsA90, entity->bit105B + 3) && BIT_TEST(FLAGS->flagsA90, entity->bit105B + 4)) {
            return 1;
        }
        break;
    case 1:
        if (BIT_TEST(FLAGS->flagsA90, entity->bit105B - 1) && BIT_TEST(FLAGS->flagsA90, entity->bit105B + 1) &&
            BIT_TEST(FLAGS->flagsA90, entity->bit105B + 2) && BIT_TEST(FLAGS->flagsA90, entity->bit105B + 3)) {
            return 1;
        }
        break;
    case 2:
        if (BIT_TEST(FLAGS->flagsA90, entity->bit105B - 2) && BIT_TEST(FLAGS->flagsA90, entity->bit105B - 1) &&
            BIT_TEST(FLAGS->flagsA90, entity->bit105B + 1) && BIT_TEST(FLAGS->flagsA90, entity->bit105B + 2)) {
            return 1;
        }
        break;
    case 3:
        if (BIT_TEST(FLAGS->flagsA90, entity->bit105B - 3) && BIT_TEST(FLAGS->flagsA90, entity->bit105B - 2) &&
            BIT_TEST(FLAGS->flagsA90, entity->bit105B - 1) && BIT_TEST(FLAGS->flagsA90, entity->bit105B + 1)) {
            return 1;
        }
        break;
    case 4:
        if (BIT_TEST(FLAGS->flagsA90, entity->bit105B - 4) && BIT_TEST(FLAGS->flagsA90, entity->bit105B - 3) &&
            BIT_TEST(FLAGS->flagsA90, entity->bit105B - 2) && BIT_TEST(FLAGS->flagsA90, entity->bit105B - 1)) {
            return 1;
        }
        break;
    }
    return 0;
}
