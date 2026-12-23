#include "game.h"
typedef struct { u8 data[0x38]; } Entry38;
struct HitRecord *fn_800DDB4C(void *a, Entry38 *entry);
void fn_800DDAF0(void *a, Entry38 *table, int count) {
    s16 i;
    for (i = 0; i < count; i++) {
        fn_800DDB4C(a, table);
        table++;
    }
}
