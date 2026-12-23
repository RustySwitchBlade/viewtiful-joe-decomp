#include "game.h"

typedef struct Part {
    f32 matrix[3][4];
    u8 pad30[0x60 - 0x30];
    GameVec3 position;
    GameVec3 rotation;
    u8 pad78[0x8C - 0x78];
    u32 flags8C;
    u8 kind90;
    u8 state91;
    u8 state92;
    u8 pad93[0xA4 - 0x93];
    f32 valueA4;
    u8 padA8[0x250 - 0xA8];
    u8 link250[0x277 - 0x250];
    u8 alpha277;
    u8 pad278[0x304 - 0x278];
    s32 handle304;
    u8 pad308[0x7EC - 0x308];
    f32 value7EC;
} Part;

extern f32 lbl_8033810C;
void fn_8019CE70(s32);
void fn_800EA618(void *link, GameEntity *entity, int mode);

/* State 0 moves the part to its matrix translation and starts it upward; state 1 lets it fall and spin while
   its alpha, copied to the entity at 0x1070, runs down to 0x10. */
void fn_80064634(GameEntity *owner, Part *part)
{
    GameEntity *other = owner->link1070;
    GameEntity *base = owner->owner1068;

    switch (part->state92) {
    case 0:
        if (part->handle304 != 0) {
            part->handle304 = 0;
            fn_8019CE70(0);
        }
        part->alpha277 = 255;
        part->flags8C |= 0x10;
        other->alpha277 = 255;
        other->flags8C |= 0x10;
        part->position.x = part->matrix[0][3];
        part->position.y = part->matrix[1][3];
        part->position.z = part->matrix[2][3];
        part->rotation.x = 0.0f;
        part->rotation.y = part->rotation.y + base->transform.rotation.y + owner->transform.rotation.y;
        part->rotation.z = 0.0f;
        fn_800EA618(part->link250, 0, -2);
        part->value7EC = 40.0f;
        part->valueA4 = 0.0f;
        part->state92++;
        break;
    case 1:
        part->value7EC -= lbl_8033810C * 1.8f;
        if (part->value7EC < -20.0f) part->value7EC = -20.0f;
        part->position.y += part->value7EC * lbl_8033810C;
        if (part->rotation.y < 1.5707964f && part->rotation.y > -1.5707964f) {
            part->position.z += 10.0f;
        } else {
            part->position.z -= 10.0f;
        }
        part->rotation.x += lbl_8033810C * 10.0f * 3.1415927f / 180.0f;
        part->valueA4 += 2.0f * lbl_8033810C;
        part->alpha277 = 255.0f - part->valueA4;
        other->alpha277 = part->alpha277;
        if (part->alpha277 <= 0x10) part->flags8C &= ~4;
        break;
    }
}
