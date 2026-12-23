#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct { u32 w[8]; } TexObj;
typedef f32 Mtx34[3][4];

void GXInitTexObj(TexObj *, void *, u16, u16, u32, u32, u32, u8);
void GXInitTexObjLOD(TexObj *, u32, u32, f32, f32, f32, u8, u8, u32);
void PSMTXScale(Mtx34, f32, f32, f32);

extern u8 lbl_8021F6A0[];
extern TexObj lbl_80264690;
extern Mtx34 lbl_802646B0[2];

void fn_800C3194(void)
{
    u8 *file = lbl_8021F6A0;
    u8 *header = file + 0x14;

    GXInitTexObj(&lbl_80264690, file + AT(u32, header, 0x8), AT(u16, header, 0x2), AT(u16, header, 0x0),
                 AT(u32, header, 0x4), AT(u32, header, 0xC), AT(u32, header, 0x10), 0);
    GXInitTexObjLOD(&lbl_80264690, 1, 1, AT(u8, header, 0x21), AT(u8, header, 0x22), AT(f32, header, 0x1C), 0,
                    AT(u8, header, 0x20), 0);
    PSMTXScale(lbl_802646B0[0], 1.0f, 0x100 / AT(u16, file, 0x14), 1.0f);
}

/* Five words nothing references, between this pool and the next function's: most likely
   the pool of a function the original linker stripped. */
const f32 lbl_8020078C[5] __attribute__((section(".rodata"))) = {0.0f, 448.0f, 512.0f, -100.0f, 0.0f};
