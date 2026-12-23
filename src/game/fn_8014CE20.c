#include "game.h"
typedef struct { u8 data[0x2C]; } Data2C;
typedef struct { s32 count; Data2C *items; } List;
extern const Data2C lbl_80208768;
extern const GameVec3 lbl_80208794;
void fn_8019CF9C(void *e);
void fn_8018D1FC(void *e, int a, GameVec3 *v, List *l, int b);
void fn_8014CE20(void *e) {
    Data2C data = lbl_80208768;
    GameVec3 v;
    List list;
    list.count = 1;
    list.items = &data;
    v = lbl_80208794;
    if (*(u32 *)((u8 *)lbl_803381B0 + 0xAF0) & 0x00800000) {
        fn_8019CF9C(e);
    } else {
        fn_8018D1FC(e, 1, &v, &list, 0);
    }
}
