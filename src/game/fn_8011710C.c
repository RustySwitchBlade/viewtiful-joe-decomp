#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void *fn_8011825C(s32 index);
void fn_80118274(s32 index, void *address);
void fn_8000AC3C(const char *path, void *buffer, s32 flags);

/* Reads an enemy data file into slot `id` and registers its two parts as `id` and `id + 2`. */
#define LOAD_ENEMY(id, path)                                     \
    do {                                                         \
        data = fn_8011825C(id);                                  \
        fn_8000AC3C(path, data, 0);                              \
        data += 0x20;                                            \
        fn_80118274(id, data + AT(u32, data, 0x8));              \
        fn_80118274((id) + 2, data + AT(u32, data, 0x10));       \
    } while (0)

void fn_8011710C(void)
{
    s8 area = AT(s8, lbl_803381B0, 0x160);
    u8 *data;

    if (area == 6 || area == 8) {
        LOAD_ENEMY(0x8E, "data/eme6.dat");
    } else if (area == 7) {
        LOAD_ENEMY(0x96, "data/eme3.dat");
        LOAD_ENEMY(0x8E, "data/eme7.dat");
    }
}
