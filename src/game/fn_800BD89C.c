#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct Boss {
    u8 pad0[0x9B6];
    s16 linked;
    u8 pad9B8[2];
    s16 parts;
    u8 pad9BC[0x1060 - 0x9BC];
    u8 *children[16];
} Boss;

extern void (*lbl_8021F20C[])(void *);
void fn_800054D8(void);
void fn_8019C5C0(void *);
void fn_8019CBF4(void *);
void fn_800A402C(void *);

void fn_800BD89C(Boss *boss)
{
    lbl_8021F20C[((u8 *)boss)[0x90]](boss);
    if (AT(s32, boss, 0x7A8) < 0) {
        s16 i;
        fn_800054D8();
        for (i = 0; i < boss->parts; i++) fn_8019C5C0(boss->children[i]);
        for (i = 0; i < boss->linked; i++) {
            u8 *child = boss->children[boss->parts + i];
            if (child != 0) {
                void **links = AT(void **, child, 0x78C);
                fn_8019CBF4(links[0]);
                fn_8019CBF4(links[1]);
                fn_800A402C(boss->children[boss->parts + i]);
            }
        }
        fn_800A402C(boss);
    }
}
