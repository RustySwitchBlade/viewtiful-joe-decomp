#include "game.h"

typedef struct Block40 {
    u32 words[16];
} Block40;

typedef struct SaveData {
    u8 pad0[0x18];
    u8 data18[0x24];
    Block40 options;
    u8 data7C[0x18];
    u8 data94[0x318];
} SaveData;

typedef struct SaveWork {
    u8 pad0[0xE0];
    u8 dataE0[0x24];
    Block40 options;
    u8 pad144[0x14C - 0x144];
    u8 data14C[0x18];
    u8 pad164[0x730 - 0x164];
    u8 data730[0x318];
} SaveWork;

#define WORK ((SaveWork *)lbl_803381B0)

extern SaveData lbl_802D8C20;
extern SaveData lbl_802D8FD0;
/* Matching aid: declared so that it returns a pointer but isn't taken for the compiler's builtin, which
   would copy inline. The original calls it without a full prototype. */
void *memcpy(void *, ...);
void fn_8011A244(void);

/* Copies four blocks of the current game into lbl_802D8C20 (fn_8011A328 copies them back, but only the
   first four bytes of data18), then into lbl_802D8FD0. */
void fn_8011A15C(void)
{
    SaveData *save = &lbl_802D8C20;

    memcpy(save->data18, WORK->dataE0, 0x24);
    memcpy(save->data7C, WORK->data14C, 0x18);
    memcpy(save->data94, WORK->data730, 0x318);
    save->options = WORK->options;
    fn_8011A244();
}

/* The same copy into lbl_802D8FD0 only (fn_8011A468 copies it back in the same way). */
void fn_8011A244(void)
{
    SaveData *save = &lbl_802D8FD0;

    memcpy(save->data18, WORK->dataE0, 0x24);
    memcpy(save->data7C, WORK->data14C, 0x18);
    memcpy(save->data94, WORK->data730, 0x318);
    save->options = WORK->options;
}
