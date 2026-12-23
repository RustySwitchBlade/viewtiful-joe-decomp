#include "game.h"
#include "game_entity.h"

int fn_800A42C4(GameEntity *entity, u32 a, int b, u32 flags, int c);
int fn_800E36CC(GameEntity *);
void fn_800FE8C0(GameEntity *, int, int);

/* Runs the entity's two states: 0 clears flag 0x20 of flags7A8, starts animation 4 and picks one of
   two flags7E8 values by which way the entity faces, 1 waits until the entity is at or below
   referenceY and calls fn_800FE8C0 by state91. */
void fn_800B272C(GameEntity *self)
{
    switch (self->state92) {
    case 0:
        self->flags7A8 &= ~0x20;
        fn_800A42C4(self, 4, 0, 0, 3);
        self->state7E7 = 1;
        self->flags7E8 = 0x80000101;
        if (self->transform.rotation.y <= 1.5707964f) {
            self->flags7E8 = 0x82000101;
        } else {
            self->flags7E8 = 0x81000101;
        }
        self->value7EC = 0.0f;
        self->state92++;
        /* falls through */
    case 1:
        fn_800E36CC(self);
        if (self->transform.position.y <= self->referenceY) {
            self->state7E7 = 0;
            if (self->state91 == 0xc) {
                fn_800FE8C0(self, 1, 0);
            } else if (self->state91 == 0x23) {
                fn_800FE8C0(self, 1, 0x19);
            } else {
                fn_800FE8C0(self, 1, 0x1f);
            }
        }
        break;
    }
}
