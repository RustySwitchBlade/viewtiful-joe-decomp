#include "game.h"

s32 fn_80129D10(s32, s32);
GameWorldObject *fn_800C513C(s32, s32, GameVec3 *);
void fn_800F947C(s32, GameVec3 *, u8);
u32 fn_8019D630(void);
f32 fn_8019D704(void);

/* In state 0: creates object 0x126 at vector19C and objects 0x3D2 to 0x3D5 at the entity's position, giving each
   of the four its own y and z in vector58 (random except for the first), then sets bit 31 of flags7A8. The state
   goes up, so this runs once. */
void fn_800C16F0(GameEntity *entity)
{
    GameWorldObject *object;
    u32 i;

    switch (entity->state92) {
    case 0:
        fn_80129D10(0, 0x70);
        object = fn_800C513C(0x126, 1, &entity->vector19C);
        if (object != NULL) {
            object->flagsD0 |= 0x2000;
            object->value9C = 0.2f;
            object->position90.z = 1.2f;
        }
        entity->state92++;
        lbl_803381B0->flagsAAC &= ~0x20000000;
        fn_800F947C(0, &entity->transform.position, entity->value831);
        for (i = 0; i < 4; i++) {
            object = fn_800C513C(0x3D2 + i, 2, &entity->transform.position);
            if (object != NULL) {
                object->flags248 |= 0x40000;
                object->group24C = entity->group794;
                object->valueC4 = 0.97f;
                object->value70 = -1.3f;
                switch (i) {
                case 0:
                    object->vector58.y = -10.0f - (f32)(i * (fn_8019D630() & 3));
                    object->vector58.z = fn_8019D704() * (f32)i;
                    break;
                case 1:
                    object->vector58.y = (f32)(fn_8019D630() & 3) + 15.0f;
                    object->vector58.z = fn_8019D704();
                    break;
                case 2:
                    object->vector58.y = (f32)(i * (fn_8019D630() & 7)) + 8.0f;
                    object->vector58.z = -3.0f - (f32)(i * (fn_8019D630() & 3));
                    break;
                case 3:
                    object->vector58.y = (f32)(i * (fn_8019D630() & 7)) + 8.0f;
                    object->vector58.z = (f32)(i * (fn_8019D630() & 3)) + 3.0f;
                    break;
                }
                object->vector58.z *= 1.5f;
                object->value88 = (f32)(i + 2) * 360.0f / 4096.0f;
            }
        }
        entity->flags7A8 |= 0x80000000;
        break;
    }
}
