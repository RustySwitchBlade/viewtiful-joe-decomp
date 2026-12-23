#include "game.h"

typedef void (*SceneStep)(void *scene);

/* fn_8015607C, fn_80156388, fn_801565F4 and fn_80156704. */
extern SceneStep lbl_80241D08[4];

/* Calls the four step functions of the scene in turn. */
void fn_80156024(void *scene)
{
    s32 count = 4;
    s16 i;

    for (i = 0; i < count; i++) {
        lbl_80241D08[i](scene);
    }
}
