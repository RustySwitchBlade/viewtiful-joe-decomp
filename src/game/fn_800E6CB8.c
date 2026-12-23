#include "game_entity.h"

void fn_800E7168(GameEntity *entity, f32 value8, f32 valueC, s32 columns, s32 rows, u32 count, const void *defs,
                 const u8 *joints, u32 pieceLimit, const void *pieceDefs, const void *unused, GameEntity *owner,
                 int linkMode);

extern const u8 lbl_80225138[];
extern const u8 lbl_80225218[];
extern const u8 lbl_8022521C[];
extern const u8 lbl_802253DC[];

/* Sets the entity up with a 3 by 9 grid, 4 pieces on its owner's nodes and 8 on the owner itself. */
void fn_800E6CB8(GameEntity *entity) {
    GameEntity *owner = (GameEntity *)entity->unk250;

    fn_800E7168(entity, 34.0f, -8.0f, 3, 9, 4, lbl_80225138, lbl_80225218, 8, lbl_8022521C, lbl_802253DC, owner, 4);
}
