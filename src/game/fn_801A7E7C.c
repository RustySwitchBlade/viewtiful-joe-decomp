#include "game.h"
#include "game_math.h"

/* The words of a drawn entity that this function reads and writes. */
typedef struct WarpEntity {
    u8 pad0[0x154];
    u8 *data154; /* the texture fn_801A7560 loads, two bytes for each texel */
    u8 size158;  /* its width and height */
    u8 pad159[0x15C - 0x159];
    s16 angle15C;
    s16 angle15E;
    u8 pad160[0x178 - 0x160];
    u32 flags178;
    u8 pad17C[0x78C - 0x17C];
    u8 *buffer78C;
} WarpEntity;

f64 fn_801B5398(f64);

/* Advances the entity's two angles and fills its texture. All texels of a row are equal: over the rows the first
 * byte follows one period of a sine from angle15C and the second byte one from angle15E. The texels are stored in
 * blocks of 4 by 4. */
void fn_801A7E7C(WarpEntity *e, s32 size, s32 step15C, s32 step15E, s32 scale0, s32 scale1)
{
    s32 row;
    s32 column;
    f64 wave;
    u8 value0;
    u8 value1;

    e->flags178 |= 8;
    e->data154 = e->buffer78C;
    e->size158 = size;
    e->angle15C += step15C;
    e->angle15E += step15E;
    if (e->angle15C >= 360) {
        e->angle15C -= 360;
    }
    if (e->angle15E >= 360) {
        e->angle15E -= 360;
    }
    for (row = 0; row < e->size158; row++) {
        s16 angle0;
        s16 angle1;

        angle0 = e->angle15C + row * (360 / e->size158);
        if (angle0 >= 360) {
            angle0 -= 360;
        }
        wave = scale0;
        wave = wave * fn_801B5398(angle0 * GAME_PI / 180.0f) + 128.0;
        value0 = wave;
        angle1 = e->angle15E + row * (360 / e->size158);
        if (angle1 >= 360) {
            angle1 -= 360;
        }
        wave = scale1;
        wave = wave * fn_801B5398(angle1 * GAME_PI / 180.0f) + 128.0;
        value1 = wave;
        for (column = 0; column < e->size158; column++) {
            s32 texel = column % 4 + column / 4 * 16 + row % 4 * 4;
            s32 blockRow = row / 4 * 4;

            texel += blockRow * e->size158;
            e->data154[texel * 2] = value0;
            e->data154[texel * 2 + 1] = value1;
        }
    }
}
