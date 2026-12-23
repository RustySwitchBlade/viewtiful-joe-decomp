#include "game.h"
#include "game_entity.h"

int fn_800A42C4(GameEntity *entity, u32 a, int b, u32 flags, int c);
int fn_800E36CC(GameEntity *);
void fn_800FE8C0(GameEntity *, int, int);

/* Runs the entity's two states: 0 starts animation 4, picks one of two flags7E8 values by which way
   the entity faces and sets value7EC to 9, 1 adds to value7EC while it is above 0, and otherwise
   sets flag 0x20 of flags7A8 and calls fn_800FE8C0. */
void fn_800B2618(GameEntity *self)
{
    f32 dt = lbl_803381B0->value52484;

    switch (self->state92) {
    case 0:
        fn_800A42C4(self, 4, 0, 0, 3);
        self->state7E7 = 1;
        self->flags7E8 = 0x80000101;
        if (self->transform.rotation.y <= 1.5707964f) {
            self->flags7E8 = 0x82000101;
        } else {
            self->flags7E8 = 0x81000101;
        }
        self->value7EC = 9.0f;
        self->state92++;
        /* falls through */
    case 1:
        fn_800E36CC(self);
        if (self->value7EC > 0.0f) {
            self->value7EC += dt * 1.4f;
        } else {
            self->flags7A8 |= 0x20;
            self->state7E7 = 1;
            fn_800FE8C0(self, 1, 1);
        }
        break;
    }
}
