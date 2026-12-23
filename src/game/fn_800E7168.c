#include "game.h"

/* The fields of Game fn_800E73B0 uses. */
typedef struct PieceGame {
    u8 pad0[0xA70];
    u32 flagsA70;
    u32 flagsA74;
    u8 padA78[0xA80 - 0xA78];
    u32 flagsA80;
    u8 padA84[0xC8C - 0xA84];
    u8 stageC8C;
    u8 areaC8D;
    u8 padC8E[0x52428 - 0xC8E];
    f32 value52428;
    u8 pad5242C[0x52478 - 0x5242C];
    f32 value52478;
} PieceGame;

typedef struct Piece {
    u32 flags;
    GameVec3 position;
    u8 pad10[0x28 - 0x10];
    s32 value28;
    void *parent2C; /* a node or an entity */
    s32 joint30;    /* the node's index, or -2 with an entity */
} Piece;

/* What fn_800DD9A0 creates a piece from. */
typedef struct PieceDef {
    u8 data[0x38];
} PieceDef;

typedef struct PieceBlock {
    u8 pad0[4];
    f32 value4;
    f32 value8;
    f32 valueC;
    f32 value10;
    f32 value14;
    f32 value18;
    u8 pad1C[0x28 - 0x1C];
    s8 columns28;
    s8 rows29;
    u8 value2A;
    u8 value2B;
    u8 value2C;
    u8 value2D;
    u8 pad2E[2];
    u8 *buffer30; /* columns28 * rows29 entries of 8 bytes */
    s32 size34;   /* of buffer30, in bytes */
    u8 *buffer38; /* 12 bytes for each of the model's count38 */
    u8 *buffer3C;
    u8 pad40[4];
    f32 value44;
    f32 value48;
    f32 value4C;
    u8 pad50[4];
    f32 value54;
    f32 value58;
    f32 value5C;
    u8 pad60[0x660 - 0x60];
    Piece *pieces[16];
} PieceBlock; /* 0x6A0 */

typedef struct PieceModel {
    u8 pad0[0x38];
    u16 count38;
} PieceModel;

typedef struct PieceModelRef {
    u8 pad0[4];
    PieceModel *model;
} PieceModelRef;

typedef struct PieceMotion {
    u8 pad0[0x38];
    f32 value38;
} PieceMotion;

typedef struct PieceEntity {
    u8 pad0[0x78];
    f32 value78;
    u8 pad7C[0x8C - 0x7C];
    u32 flags8C;
    u8 kind90;
    u8 state91;
    u8 pad92[0x9C - 0x92];
    s16 mode9C;
    u8 pad9E[0xC8 - 0x9E];
    PieceModelRef *modelC8;
    PieceMotion motion; /* 0xCC */
    u8 pad108[0x178 - 0x108];
    u32 flags178;
    u8 pad17C[0x250 - 0x17C];
    GameEntity *owner250;
    u8 pad254[0x2C1 - 0x254];
    u8 value2C1;
    u8 pad2C2[0x770 - 0x2C2];
    PieceBlock *block770;
    u8 pad774[0x78C - 0x774];
    u8 *buffer78C;
} PieceEntity;

#define GAME ((PieceGame *)lbl_803381B0)
#define ALIGN32(x) (((x) + 31) & ~31)

void *memset();
void fn_800EA618(void *link, GameEntity *entity, int mode);
Piece *fn_800DD9A0(PieceEntity *entity, const PieceDef *def);
void *fn_8019D610(u32 id, s32 index);
s32 fn_8019D630(void);
void fn_800E77E0(PieceEntity *entity, u32 count, s32 set);

/* Links the entity to its owner, lays out the PieceBlock and the three buffers behind it in the memory at buffer78C, then
   creates `count` pieces that hang on the owner's nodes `joints` and, unless value78 is above 1, `pieceLimit` pieces that
   hang on the owner itself. Only the latter are listed in the block. */
void fn_800E7168(PieceEntity *entity, f32 value8, f32 valueC, s32 columns, s32 rows, u32 count, const PieceDef *defs,
                 const u8 *joints, u32 pieceLimit, const PieceDef *pieceDefs, const void *unused, GameEntity *owner,
                 int linkMode) {
    PieceBlock *block;
    PieceModel *model;
    Piece *piece;
    void *node;
    u8 *buffer;
    u32 pieceCount = pieceLimit;
    s32 size;
    s32 offset;
    s16 i;

    if (entity->value78 > 1.0f) {
        pieceCount = 0;
    }
    entity->flags8C &= ~0x40000;
    entity->flags8C |= 0x40;
    entity->value2C1 = 2;
    entity->kind90 = 1;
    entity->flags178 |= 0x20000;
    fn_800EA618(&entity->owner250, owner, linkMode);

    buffer = entity->buffer78C;
    entity->block770 = (PieceBlock *)buffer;
    memset(buffer, 0, sizeof(PieceBlock));
    block = entity->block770;
    block->value4 = 0.0f;
    block->value8 = value8;
    block->valueC = valueC;
    block->value10 = 0.0f;
    block->value14 = 0.0f;
    block->value18 = 0.0f;
    block->columns28 = columns;
    block->rows29 = rows;
    block->value2A = 0;
    block->value2B = columns - 1;
    block->value2C = 0;
    block->value2D = 0;
    block->value44 = 1.1f;
    block->value48 = 0.5f;
    block->value4C = 0.1f;
    block->value54 = 1.4f;
    block->value58 = 0.4f;
    block->value5C = 0.1f;

    size = block->columns28 * block->rows29 * 8;
    block->buffer30 = buffer + sizeof(PieceBlock);
    offset = sizeof(PieceBlock) + ALIGN32(size);
    block->size34 = size;
    model = entity->modelC8->model;
    block->buffer38 = buffer + offset;
    offset += ALIGN32(model->count38 * 12);
    block->buffer3C = buffer + offset;

    for (i = 0; i < count; i++) {
        piece = fn_800DD9A0(entity, &defs[i]);
        node = fn_8019D610(owner->value84, joints[i]);
        piece->joint30 = joints[i];
        piece->value28 = 0;
        piece->parent2C = node;
    }
    for (i = 0; i < pieceCount; i++) {
        piece = fn_800DD9A0(entity, &pieceDefs[i]);
        block->pieces[i] = piece;
        piece->joint30 = -2;
        piece->value28 = 0;
        piece->parent2C = owner;
    }
}

/* Clears or sets bit 0 of every piece's flags, then moves the pieces that have it set. Mode 0 moves them along -z and
   starts them over at z 300, their offset's y less 10 (plus lift); modes 1 and 2 (bits 0x200 and 0x400 of the owner's
   flags174) move them up or down and start them over at a random y and z. */
void fn_800E73B0(PieceEntity *entity, u32 count, GameVec3 *offsets) {
    PieceMotion *motion = &entity->motion;
    GameEntity *owner = entity->owner250;
    PieceBlock *block = entity->block770;
    Piece *piece;
    f32 lift;
    u32 pieceCount = count;
    s32 mode;
    s16 i;

    if (entity->value78 > 1.0f) {
        pieceCount = 0;
    }
    if (owner->flags178 & 0x04000000) {
        fn_800E77E0(entity, pieceCount, 0);
    } else {
        fn_800E77E0(entity, pieceCount, 1);
    }
    if (GAME->flagsA80 & 2) {
        entity->motion.value38 = 0.1f;
    }
    if (entity->state91 == 0) {
        GAME->value52428 = 1.0f;
        if (GAME->flagsA74 & 0x20000000) {
            GAME->value52428 = 3.0f;
        }
        lift = 0.0f;
        if (GAME->stageC8C == 9 && GAME->areaC8D == 2 && (GAME->flagsA70 & 0x08000000)) {
            lift = 40.0f;
        }
        if (GAME->flagsA74 & 0x20000000) {
            lift = 50.0f;
        }
        mode = 0;
        if (owner->flags174 & 0x200) {
            mode = 1;
        }
        if (owner->flags174 & 0x400) {
            mode = 2;
        }
        for (i = 0; i < pieceCount; i++) {
            piece = block->pieces[i];
            if (piece->flags & 1) {
                switch (mode) {
                case 0:
                    if (entity->mode9C != 0) {
                        piece->position.x = offsets[i].x;
                        piece->position.y = offsets[i].y + lift;
                        piece->position.z = offsets[i].z;
                    }
                    piece->position.x += GAME->value52478 * 0.0f * motion->value38 * GAME->value52428;
                    piece->position.y += GAME->value52478 * 0.5f * motion->value38 * GAME->value52428;
                    piece->position.z += GAME->value52478 * -4.0f * motion->value38 * GAME->value52428;
                    if (piece->position.z < -300.0f) {
                        piece->position.z = 300.0f;
                        piece->position.y = offsets[i].y + -10.0f + lift;
                    }
                    break;
                case 1:
                    piece->position.y += GAME->value52478 * 100.0f * motion->value38;
                    if (piece->position.y > 400.0f) {
                        piece->position.z = (s8)((s8)fn_8019D630() % 50);
                        piece->position.y = -fn_8019D630();
                    }
                    break;
                case 2:
                    piece->position.y -= GAME->value52478 * 100.0f * motion->value38;
                    if (piece->position.y < -200.0f) {
                        piece->position.z = (s8)((s8)fn_8019D630() % 50);
                        piece->position.y = fn_8019D630() + 100.0f;
                    }
                    break;
                }
            }
        }
        entity->mode9C = mode;
    }
}
