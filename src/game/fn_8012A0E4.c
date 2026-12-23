#include "game.h"

typedef struct HandleWork {
    u8 pad[0x52434];
    s32 handles[2];
    u16 ids[2];
    u16 prevIds[2];
} HandleWork;
typedef struct Path16 { char s[16]; } Path16;

extern Path16 lbl_80206510;
extern char lbl_8030BA80[];
s32 fn_80123C44(s32, u16, char *);
void fn_80124064(s32, s32, s32, s32);

void fn_8012A0E4(s32 index, s32 id) {
    Game *game = lbl_803381B0;
    s32 handle;

    if (!(*(u32 *)((u8 *)game + 0x574) & 0x10000000) && ((HandleWork *)game)->handles[index] == 0) {
        *(Path16 *)lbl_8030BA80 = lbl_80206510;
        lbl_8030BA80[10] = *((u8 *)game + 0xC8C) + '0';
        handle = fn_80123C44(0, id, lbl_8030BA80);
        fn_80124064(handle, 3, 0, 0);
        ((HandleWork *)lbl_803381B0)->handles[index] = handle;
        ((HandleWork *)lbl_803381B0)->prevIds[index] = ((HandleWork *)lbl_803381B0)->ids[index];
        ((HandleWork *)lbl_803381B0)->ids[index] = id;
    }
}
