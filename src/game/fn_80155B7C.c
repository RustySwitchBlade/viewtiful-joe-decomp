#include "game.h"

typedef struct Scene {
    u8 pad0[0x90];
    u8 phase;
    u8 pad91[0x47];
    GameEntity *actors[4];
} Scene;

typedef void (*SceneHandler)(Scene *scene);

void fn_80155C9C(Scene *scene);
void fn_80156024(Scene *scene);
void fn_8019CF9C(Scene *scene);
s32 fn_8012A0C4(s32, s32);
void fn_80129D10(s32, s32);

void fn_80155B7C(Scene *scene)
{
    SceneHandler handlers[2] = {fn_80155C9C, fn_80156024};
    Game *game = lbl_803381B0;
    s16 i;

    if (*(u32 *)((u8 *)game + 0x120) & 0x4000) {
        handlers[scene->phase](scene);
        for (i = 0; i <= 3; i++) {
            if (scene->actors[i] != NULL) {
                scene->actors[i]->state95 = 4;
            }
        }
        fn_8019CF9C(scene);
    } else {
        if (!(game->flagsA90 & 0x40) && !(game->flagsA70 & 0x08004000)) {
            if (fn_8012A0C4(1, 10) == 0) {
                fn_80129D10(1, 10);
            }
            if (fn_8012A0C4(1, 11) == 0) {
                fn_80129D10(1, 11);
            }
        }
        handlers[scene->phase](scene);
    }
}
