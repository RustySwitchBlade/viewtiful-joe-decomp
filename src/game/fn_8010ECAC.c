#include "game.h"
#include "game_math.h"

typedef struct Player {
    u8 pad0[0xFB8];
    u8 *icons[6];
    u8 padFD0[0x28A8 - 0xFD0];
    f32 value28A8;
} Player;

u8 *fn_800C5228(s32 id, s32 tag, GameVec3 *position, s32 parent);
void fn_8010EC3C(u8 *icon, s32 row);

void fn_8010ECAC(Player *player)
{
    GameVec3 position;
    u8 *icon;
    u32 i;

    player->value28A8 = -4.0f;
    position.z = 0.0f;
    position.x = 0.0f;
    position.y = -20.0f;
    for (i = 0; i < 3; i++) {
        icon = fn_800C5228(0, 9, &position, 2);
        if (icon != 0) {
            fn_8010EC3C(icon, 0);
        }
        player->icons[i] = icon;
        position.x += 256.0f;
    }
    position.x = 0.0f;
    position.y = 468.0f;
    for (i = 0; i < 3; i++) {
        icon = fn_800C5228(0, 9, &position, 2);
        if (icon != 0) {
            fn_8010EC3C(icon, 1);
        }
        player->icons[i + 3] = icon;
        position.x += 256.0f;
    }
}
