#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct Color { u8 r, g, b, a; } Color;

void GXSetNumChans(s32);
void GXSetChanCtrl(s32, s32, s32, s32, s32, s32, s32);
void GXSetChanMatColor(s32, Color);

void fn_800C45D4(void *thing)
{
    Color color;
    GXSetNumChans(1);
    GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
    color.r = AT(f32, thing, 0xA8);
    color.g = AT(f32, thing, 0xAC);
    color.b = AT(f32, thing, 0xB0);
    color.a = AT(f32, thing, 0xB4);
    GXSetChanMatColor(4, color);
}
