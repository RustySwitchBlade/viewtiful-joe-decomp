#include "types.h"
#define AT(T,p,o) (*(T *)((u8 *)(p)+(o)))
f32 fn_8019D6A4(void);
u32 fn_8019D630(void);
void fn_8013BC10(u8 *e)
{
    switch (AT(u8,e,0x93)) {
    case 0:
        AT(f32,e,0x70) = AT(f32,e,0x194) = -1.5707964f;
        AT(f32,e,0xA4) = fn_8019D6A4() + 0.8f;
        AT(f32,e,0xA8) = fn_8019D6A4() * 3.0f + 1.0f;
        AT(f32,e,0xAC) = (u8)(fn_8019D630() % 100) + 150;
        if (!(fn_8019D630() & 1)) {
            AT(f32,e,0xA8) = -AT(f32,e,0xA8);
            AT(f32,e,0x70) = AT(f32,e,0x194) = 1.5707964f;
        }
        AT(u8,e,0x93)++;
        break;
    case 1:
        if (AT(f32,e,0x68) > -AT(f32,e,0xAC)) {
            AT(f32,e,0x68) = AT(f32,e,0x18C) = AT(f32,e,0x18C) - AT(f32,e,0x7C0);
        }
        AT(f32,AT(void *,e,0x250),0x194) += AT(f32,e,0xA8) * 3.1415927f / 180.0f;
        break;
    }
    AT(f32,AT(void *,e,0x250),0x188) += AT(f32,e,0xA4);
}
