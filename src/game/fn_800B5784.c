#include "game.h"
#include "game_entity.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void fn_800A1B68(GameEntity *e);
void fn_8019C7CC(void *);
f32 fn_800E9F74(f32 value, int mode);

void fn_800B5784(GameEntity *e)
{
    f32 dt = AT(f32, lbl_803381B0, 0x52484);

    switch (e->state92) {
    case 0:
        e->flags8C &= ~0x9004;
        AT(f32, e, 0x7DC) = 0.0f;
        fn_800A1B68(e);
        e->flags7A8 |= 0x10;
        AT(f32, e, 0xAC) = 0.0f;
        fn_8019C7CC(AT(void *, e, 0x1078));
        fn_8019C7CC(AT(void *, e, 0x1074));
        e->state92++;
    case 1: case 2: case 3: case 4: case 5:
    case 6: case 7: case 8: case 9: case 10:
        AT(f32, e, 0xAC) = fn_800E9F74(AT(f32, e, 0xAC) - dt, 2);
        if (AT(f32, e, 0xAC) <= 0.0f) {
            AT(f32, e, 0xAC) = 10.0f;
            e->state92++;
        }
        break;
    case 11:
        e->flags8C &= ~0x9000;
        e->flags7A8 |= 0x80000000;
        break;
    }
}
