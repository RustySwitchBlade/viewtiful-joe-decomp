#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct { u32 w[8]; } TexObj;

void GXInitTexObj(TexObj *, void *, u16, u16, u32, u32, u32, u8);
void GXInitTexObjLOD(TexObj *, u32, u32, f32, f32, f32, u8, u8, u32);
void fn_801A4BD8(void *);
u8 **TEXGet(void *, s32);

void fn_801A8E04(void *tex, TexObj *obj, s32 repeat)
{
    u32 wrapS;
    u32 wrapT;
    u8 **img;

    if (repeat == 0) {
        wrapS = 0;
        wrapT = 0;
    } else {
        wrapS = 1;
        wrapT = 1;
    }
    fn_801A4BD8(tex);
    img = TEXGet(tex, 0);
    GXInitTexObj(obj, AT(void *, *img, 0x8), AT(u16, *img, 0x2), AT(u16, *img, 0x0), AT(u32, *img, 0x4), wrapS, wrapT, 0);
    GXInitTexObjLOD(obj, AT(u32, *img, 0x14), AT(u32, *img, 0x18), AT(u8, *img, 0x21), AT(u8, *img, 0x22),
                    AT(f32, *img, 0x1C), 0, AT(u8, *img, 0x20), 0);
}
