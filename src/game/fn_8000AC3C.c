#include "types.h"

void fn_8000A99C(int a, int b, int c, int d);

void fn_8000AC3C(int a, int b, int c) {
    fn_8000A99C(a, b, 0, c ? 1 : 0x101);
}

void fn_8000AC70(int a, int b, int c) {
    fn_8000A99C(a, b, 0, c ? 0x4001 : 0x4101);
}
