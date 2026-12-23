#include "game.h"
#include "game_entity.h"

/* The object fn_800C513C returns: the fields this file uses. */
typedef struct Piece {
    u8 pad0[0xD7];
    u8 valueD7;
    u32 valueD8;
    u8 padDC[0xF8 - 0xDC];
    f32 valueF8;
    u8 padFC[0x10C - 0xFC];
    u32 value10C;
    u8 pad110[0x24D - 0x110];
    u8 value24D;
} Piece;

f32 fn_8003320C(GameVec3 *a, GameVec3 *b);
s32 fn_800C4C4C(Piece *piece);
Piece *fn_800C513C(s32 id, s32 a, GameVec3 *position);
void fn_800C52FC(Piece *piece, u32 a, s32 b, s32 c, s32 d, f32 e, f32 f, f32 g, f32 h);
u32 fn_8019D630(void);

/* Creates an object with id 0x2B8 at a position. With kind 2 the third argument of fn_800C52FC grows
   with the square of the distance from lbl_802C6280; the other kinds pass a fixed one. valueD7 starts
   at a random step below valueD8 past value24D. */
Piece *fn_800B0E1C(GameVec3 *position, s32 kind, f32 scale)
{
    Piece *piece = fn_800C513C(0x2B8, 0, position);

    if (piece != NULL) {
        if (kind == 2) {
            f32 distance = fn_8003320C(&lbl_802C6280.transform.position, position);
            f32 ratio = lbl_803381B0->period / 1.5f;
            f32 squared;
            f32 clamped;

            ratio = distance / ratio;
            squared = ratio * ratio;
            if (squared > 0.8f) {
                squared = 1.0f;
            }
            clamped = squared < 0.1f ? 0.1f : squared;
            fn_800C52FC(piece, 0, (u8)(clamped * 250.0f), 0x10, 0, 0.1f, scale, 0.0f, 0.0f);
        } else if (kind == 0) {
            fn_800C52FC(piece, 0, 0xF0, 0x10, 0, 0.6f, scale, 0.0f, 0.0f);
        } else {
            fn_800C52FC(piece, 0, 0xF0, 0x10, 0, 1.0f, scale, 0.0f, 0.0f);
        }
        piece->valueD7 = piece->value24D;
        piece->valueF8 = 0.0f;
        piece->valueD7 += fn_8019D630() % piece->valueD8;
        fn_800C4C4C(piece);
        piece->value10C = 0x02000007;
    }
    return piece;
}
