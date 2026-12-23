#include "game.h"
typedef struct { u8 data[0x38]; } Entry38;
void fn_800DD9A0(void *a, Entry38 *entry);
void fn_800DDA94(void *a, Entry38 *table, int count) {
    s16 i;
    for (i = 0; i < count; i++) {
        fn_800DD9A0(a, table);
        table++;
    }
}
