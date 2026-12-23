#include "game.h"

/* The words of a drawn entity that this function reads and writes. */
typedef struct NoiseEntity {
    u8 pad0[0x154];
    u8 *data154; /* the texture fn_801A7560 loads, two bytes for each texel */
    u8 size158;  /* its width and height */
    u8 pad159[0x178 - 0x159];
    u32 flags178;
    u8 pad17C[0x78C - 0x17C];
    u8 *buffer78C;
} NoiseEntity;

s32 fn_8019D630(void);

/* Adds a random step to both bytes of every texel of the entity's texture and keeps them within limit0 and limit1
 * of 0x80. The texels are stored in blocks of 4 by 4. */
void fn_801A80F8(NoiseEntity *e, u8 size, s32 range0, s32 range1, s32 limit0, s32 limit1)
{
    s32 row;
    s32 column;

    e->flags178 |= 8;
    e->data154 = e->buffer78C;
    e->size158 = size;
    for (row = 0; row < e->size158; row++) {
        for (column = 0; column < e->size158; column++) {
            s32 texel = column % 4 + column / 4 * 16 + row % 4 * 4;
            s32 blockRow = row / 4 * 4;

            texel += blockRow * e->size158;
            e->data154[texel * 2] += (s8)fn_8019D630() % range0;
            e->data154[texel * 2 + 1] += (s8)fn_8019D630() % range1;
            if (e->data154[texel * 2] > limit0 + 0x80) {
                e->data154[texel * 2] = limit0 + 0x80;
            }
            if (e->data154[texel * 2] < 0x80 - limit0) {
                e->data154[texel * 2] = 0x80 - limit0;
            }
            if (e->data154[texel * 2 + 1] > limit1 + 0x80) {
                e->data154[texel * 2 + 1] = limit1 + 0x80;
            }
            if (e->data154[texel * 2 + 1] < 0x80 - limit1) {
                e->data154[texel * 2 + 1] = 0x80 - limit1;
            }
        }
    }
}
