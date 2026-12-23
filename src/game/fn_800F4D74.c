#include "game.h"

/* The parts of the entity this function uses. */
typedef struct Entity4D74 {
    u8 pad0[0xA4];
    f32 valueA4;
    u8 padA8[0x178 - 0xA8];
    u32 flags178;
    u8 pad17C[0x27C - 0x17C];
    f32 matrix27C[3][4];
} Entity4D74;

void PSMTXTrans(f32 (*m)[4], f32 x, f32 y, f32 z);

/* Raises valueA4 by 0.05 * value52484, starting again at 0 above 1, and makes matrix27C the translation
   (valueA4, 0, 1). */
void fn_800F4D74(Entity4D74 *entity)
{
    f32 dt = lbl_803381B0->value52484;

    entity->flags178 |= 0x10;
    entity->valueA4 += dt * 0.05f;
    if (entity->valueA4 > 1.0f) {
        entity->valueA4 = 0.0f;
    }
    PSMTXTrans(entity->matrix27C, entity->valueA4, 0.0f, 1.0f);
}
