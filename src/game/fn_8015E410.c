#include "game.h"
#include "game_entity.h"

u32 fn_8019D630(void);
GameWorldObject *fn_800C513C(s32, s32, GameVec3 *);
void fn_800C52FC(GameWorldObject *, u32, int, int, int, f32, f32, f32, f32);

/* Spawns object 0x248 at a random x/z offset from the given position, with a random angle and flag 4 set at random. */
void fn_8015E410(GameVec3 *base) {
    GameVec3 position;
    GameWorldObject *object;

    position.x = base->x + (s8)fn_8019D630() * 2 % 400;
    position.y = base->y;
    position.z = base->z + (s8)fn_8019D630() * 2 % 400;
    object = fn_800C513C(0x248, 0, &position);
    if (object != NULL) {
        fn_800C52FC(object, 0x8000, 0xF0, 0x10, 0, 0.96f, 9.0f, 0.0f, 0.0f);
        object->flags10C = 0x1040100;
        object->flagsD0 |= 0x80;
        object->vector74.x = GAME_PI / 2;
        object->vector74.y = (s32)(fn_8019D630() * 2) % 360 * GAME_PI / 180.0f;
        if (fn_8019D630() & 1) {
            object->flagsD0 |= 4;
        }
    }
}
