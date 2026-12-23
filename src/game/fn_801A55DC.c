#include "game.h"

typedef f32 Mtx[3][4];

/* A blend of up to three matrices, with weights in percent. */
typedef struct Blend {
    u8 index[3];
    u8 count;
    u8 weight[4];
} Blend;

extern Mtx lbl_8030BFA4[];
void *memset();   /* no prototype: the original call sets cr1 as for an undeclared parameter list */
void PSMTXReorder(Mtx, void *);

/* Writes the weighted sums of the matrices in lbl_8030BFA4, reordered, to the locked cache.
   The last weight of each blend is whatever the others leave of 1. */
void fn_801A55DC(Blend *blend, u32 count)
{
    Mtx sum;
    u32 i;
    u32 j;

    for (i = 0; i < count; i++) {
        f32 total;
        memset(sum, 0, sizeof(sum));
        total = 0.0f;
        for (j = 0; j < blend->count; j++) {
            f32 weight = blend->weight[j] / 100.0f;
            if (j == blend->count - 1) weight = 1.0f - total;
            total += weight;
            sum[0][0] += lbl_8030BFA4[blend->index[j]][0][0] * weight;
            sum[0][1] += lbl_8030BFA4[blend->index[j]][0][1] * weight;
            sum[0][2] += lbl_8030BFA4[blend->index[j]][0][2] * weight;
            sum[0][3] += lbl_8030BFA4[blend->index[j]][0][3] * weight;
            sum[1][0] += lbl_8030BFA4[blend->index[j]][1][0] * weight;
            sum[1][1] += lbl_8030BFA4[blend->index[j]][1][1] * weight;
            sum[1][2] += lbl_8030BFA4[blend->index[j]][1][2] * weight;
            sum[1][3] += lbl_8030BFA4[blend->index[j]][1][3] * weight;
            sum[2][0] += lbl_8030BFA4[blend->index[j]][2][0] * weight;
            sum[2][1] += lbl_8030BFA4[blend->index[j]][2][1] * weight;
            sum[2][2] += lbl_8030BFA4[blend->index[j]][2][2] * weight;
            sum[2][3] += lbl_8030BFA4[blend->index[j]][2][3] * weight;
        }
        PSMTXReorder(sum, (void *)(0xE0000000 + i * sizeof(Mtx)));
        blend++;
    }
}
