#include "game.h"

void fn_8008B094(GameEntity *);
void fn_8008B368(GameEntity *);
void fn_8008B444(GameEntity *);
void fn_8008BAA4(GameEntity *);
void fn_8008BC4C(GameEntity *);
void fn_8008C05C(GameEntity *);
void fn_8008BF4C(GameEntity *);

/* Runs the handler for state91. When state94 is 0x90 it also lowers timer9D4 by 5 degrees, keeps it between -pi and
   pi, and copies it to rotation.y. */
void fn_8008AF80(GameEntity *e) {
    void (*handlers[])(GameEntity *) = {
        fn_8008B094, fn_8008B368, fn_8008B444, fn_8008BAA4, fn_8008BC4C, fn_8008C05C, fn_8008BF4C,
    };

    handlers[e->state91](e);
    if (e->state94 == 0x90) {
        e->timer9D4 -= 0.08726647f;
        while (e->timer9D4 >= 3.1415927f) {
            e->timer9D4 -= 6.2831855f;
        }
        while (e->timer9D4 <= -3.1415927f) {
            e->timer9D4 += 6.2831855f;
        }
        e->transform.rotation.y = e->timer9D4;
    }
}
