#include "game.h"

void *fn_8012658C(s32);

void fn_80128F6C(void *arg0) {
    s32 temp_r3_2;
    void *temp_r3;

    if ((s32) (*(s32 *)((u8 *)arg0 + 0x10)) != 0) {
        temp_r3 = fn_8012658C((*(s32 *)((u8 *)arg0 + 0x10)));
        if (temp_r3 != NULL) {
            temp_r3_2 = (*(s32 *)((u8 *)temp_r3 + 0x14));
            if (temp_r3_2 != 0) {
                (*(s32 *)((u8 *)arg0 + 0x754)) = temp_r3_2;
            }
        }
    }
}
