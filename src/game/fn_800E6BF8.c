#include "game_entity.h"

void fn_800E7168(GameEntity *entity, f32 value8, f32 valueC, s32 columns, s32 rows, u32 count, const void *defs,
                 const u8 *joints, u32 pieceLimit, const void *pieceDefs, const void *unused, GameEntity *owner,
                 int linkMode);

extern const u8 lbl_80224E10[];
extern const u8 lbl_80224EF0[];
extern const u8 lbl_80224EF4[];
extern const u8 lbl_802250B4[];

/* Sets the entity up with a 9 by 9 grid, 4 pieces on its owner's nodes and 8 on the owner itself. */
void fn_800E6BF8(GameEntity *entity) {
    GameEntity *owner = (GameEntity *)entity->unk250;

    fn_800E7168(entity, 21.0f, -16.0f, 9, 9, 4, lbl_80224E10, lbl_80224EF0, 8, lbl_80224EF4, lbl_802250B4, owner, 2);
}
