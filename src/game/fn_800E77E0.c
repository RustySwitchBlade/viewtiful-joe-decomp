#include "game.h"

typedef struct Piece {
    u32 flags;
    GameVec3 position;
} Piece;

typedef struct PieceBlock {
    u8 pad0[0x660];
    Piece *pieces[1];
} PieceBlock;

typedef struct PieceEntity {
    u8 pad0[0x770];
    PieceBlock *block770;
} PieceEntity;

/* Clears (set == 0) or sets bit 0 of the flags of the first count pieces. */
void fn_800E77E0(PieceEntity *entity, u32 count, s32 set) {
    PieceBlock *block = entity->block770;
    Piece *piece;
    s16 i;

    for (i = 0; i < count; i++) {
        piece = block->pieces[i];
        if (piece != NULL) {
            if (set == 0) {
                piece->flags &= ~1;
            } else {
                piece->flags |= 1;
            }
        }
    }
}
