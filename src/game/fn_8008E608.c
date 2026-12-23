#include "game.h"

s32 fn_8019D630(void);

/* Moves the entity by state91: 1 lowers position.x by 3; 2 and 3 first clear index9C and step state92, then lower
   position.x by 2 or 1 and set rotation.x to a random -1, 0 or 1 degree. 3 also lowers position.y by 3 and turns
   rotation.z by -1 degree a call, down to -90 degrees. */
void fn_8008E608(GameEntity *e) {
    switch (e->state91) {
    case 0:
        break;
    case 1:
        e->transform.position.x -= 3.0f;
        break;
    case 2:
        switch (e->state92) {
        case 0:
            e->state92++;
            e->index9C = 0;
            break;
        case 1:
            e->transform.position.x -= 2.0f;
            e->transform.rotation.x = (s8)((s8)fn_8019D630() % 2) * GAME_PI / 180.0f;
            break;
        }
        break;
    case 3:
        switch (e->state92) {
        case 0:
            e->state92++;
            e->index9C = 0;
            break;
        case 1:
            e->transform.position.x -= 1.0f;
            e->transform.position.y -= 3.0f;
            e->transform.rotation.x = (s8)((s8)fn_8019D630() % 2) * GAME_PI / 180.0f;
            e->transform.rotation.z -= GAME_PI / 180.0f;
            if (e->transform.rotation.z < -GAME_PI / 2.0f) {
                e->transform.rotation.z = -GAME_PI / 2.0f;
            }
            break;
        }
        break;
    }
}
