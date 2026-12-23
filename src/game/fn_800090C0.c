#include "game.h"

void fn_80008264(s8 state, s8 step);

/* Goes to the state that reports a failed CARD library call; the codes with an empty case change nothing. */
void fn_800090C0(s32 chan, s32 result)
{
    switch (result) {
    case -2:
        fn_80008264(10, 0);
        break;
    case -3:
        fn_80008264(9, 0);
        break;
    case -5:
        fn_80008264(11, 0);
        break;
    case -6:
        fn_80008264(6, 0);
        break;
    case -8:
    case -9:
        fn_80008264(5, 0);
        break;
    case -13:
        fn_80008264(6, 0);
        break;
    case -10:
    case -11:
    case -50:
        fn_80008264(7, 0);
        break;
    case -128:
        fn_80008264(11, 0);
        break;
    case -1:
    case -4:
    case -7:
    case -12:
    case -14:
        break;
    }
}
