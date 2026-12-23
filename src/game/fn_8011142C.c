#include "game.h"
#include "game_math.h"

typedef struct Spawner {
    u8 pad0[0x158];
    u8 *objects[16];
} Spawner;

u8 *fn_800C5228(s32 id, s32 tag, GameVec3 *position, s32 parent);
void fn_80111C04(u8 *);

void fn_8011142C(Spawner *s)
{
    s32 ids[3][4] = {
        {0xB8, 0xB7, 0x00, 0x00},
        {0xB8, 0xB7, 0xB8, 0x00},
        {0xB8, 0x17, 0xB6, 0xB8},
    };
    GameVec3 position = {350.0f, 350.0f, 0.0f};
    s32 row = 0;
    u8 *object;
    s16 i;

    for (i = 0; i < row + 2; i++) {
        if (i > 0) {
            position.x += 56.0f;
        }
        object = fn_800C5228(ids[row][i], 0x2A, &position, (u16)(0x15 - i));
        if (object != 0) {
            fn_80111C04(object);
            s->objects[i + 6] = object;
        }
    }
}
