#include "game.h"

typedef struct Panel {
    u8 pad0[0x158];
    void *icons[3];
} Panel;

void *fn_800C5228(s32 id, s32 tag, GameVec3 *position, s32 parent);
void fn_80111C04(void *icon);

void fn_801112FC(Panel *panel)
{
    s32 ids[4][4] = {
        {0xB3, 0x17, 0xBD, 0},
        {0xB7, 0xC1, 0xB6, 0},
        {0xC0, 0x18, 0, 0},
        {0xBD, 0xB6, 0, 0},
    };
    GameVec3 position = {80.0f, 350.0f, 0.0f};
    void *icon;
    s16 row = 0;
    s16 count = 3;
    s16 i;

    for (i = 0; i < count; i++) {
        if (i > 0) {
            position.x += 56.0f;
        }
        icon = fn_800C5228(ids[row][i], 0x2A, &position, (u16)(21 - i));
        if (icon != NULL) {
            fn_80111C04(icon);
            panel->icons[i] = icon;
        }
    }
}
