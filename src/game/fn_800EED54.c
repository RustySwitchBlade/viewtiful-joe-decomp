#include "game.h"
void fn_800EED98(void *);
void fn_800EEEBC(void *);
void fn_800EED54(u8 *e) {
    switch (e[0x95]) {
    case 0:
        break;
    case 1:
        fn_800EED98(e);
        break;
    case 2:
        fn_800EEEBC(e);
        break;
    }
}
