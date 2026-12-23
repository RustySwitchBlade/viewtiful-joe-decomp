#include "game.h"
#include "game_entity.h"

typedef struct { u8 data[0x38]; } Entry38;

extern Entry38 lbl_80235620[2];
extern Entry38 lbl_80235690[2];

GameEntity *fn_800F47C8(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, u8);
void fn_800DDA94(GameEntity *entity, Entry38 *table, s32 count);

/* Calls fn_800F47C8 with a fixed list of ids and positions. The last two entities get two flag bits and a
 * two-entry table each. Then sets a bit in the game's flags.
 */
void fn_80116D48(void) {
    GameEntity *entity;

    fn_800F47C8(-1, 0x10100047, 0x6D, 0, 0xFF, 0.0f, 0.0f, 0.0f, 0.0f, 0x202, 0);
    fn_800F47C8(-1, 0x10100047, 0x6E, 0, 0xFF, 0.0f, 0.0f, 525.0f, 0.0f, 0x202, 0);
    fn_800F47C8(-1, 0x10100047, 0x6F, 0, 0xFF, 0.0f, 0.0f, 250.0f, 0.0f, 0x202, 0);
    fn_800F47C8(-1, 0x10100047, 0x70, 0, 0xFF, 0.0f, 0.0f, 40.0f, 0.0f, 0x202, 0);
    fn_800F47C8(-1, 0x10100047, 0x78, 0, 0xFF, 0.0f, 0.0f, -130.0f, 0.0f, 0x202, 0);
    fn_800F47C8(-1, 0x10100047, 0x79, 0, 0xFF, 0.0f, 0.0f, 750.0f, 0.0f, 0x202, 0);

    entity = fn_800F47C8(-1, 0x10100047, 0x71, 0, 0xFF, 0.0f, 0.0f, 150.0f, -600.0f, 0x202, 0);
    entity->flags8C |= 0x18000;
    fn_800DDA94(entity, lbl_80235620, 2);

    entity = fn_800F47C8(-1, 0x10100047, 0x72, 0, 0xFF, 0.0f, 0.0f, 150.0f, 600.0f, 0x202, 0);
    entity->flags8C |= 0x18000;
    fn_800DDA94(entity, lbl_80235690, 2);

    lbl_803381B0->flagsA70 |= 0x1000;
}
