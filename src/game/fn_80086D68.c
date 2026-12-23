#include "game.h"

void fn_80129E1C(s32, s32, s32);

typedef struct ObjList { u8 pad[0xFE0]; void *objs[5]; } ObjList;
void fn_80086D68(void *arg0) {
    s32 i;
    void *temp_r9;

    for (i = 0; i < 5; i++) {
        temp_r9 = ((ObjList *)arg0)->objs[i];
        if (temp_r9 != NULL) {
            (*(f32 *)((u8 *)temp_r9 + 0xC4)) = (f32) 0.9f;
            (*(s32 *)((u8 *)temp_r9 + 0xD0)) = (s32) ((*(s32 *)((u8 *)temp_r9 + 0xD0)) & 0xFFFFDFFF);
            (*(s32 *)((u8 *)temp_r9 + 0x10C)) = 0x01040100;
            (*(u16 *)((u8 *)temp_r9 + 0xD4)) = 0;
            (*(f32 *)((u8 *)temp_r9 + 0x9C)) = (f32) 0.02f;
            (*(u8 *)((u8 *)temp_r9 + 0xA4)) = 2;
        }
        ((ObjList *)arg0)->objs[i] = NULL;
    }
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) & 0xFFFF6FFF);
    (*(s32 *)((u8 *)arg0 + 0x7A8)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x7A8)) | 0x80000000);
    fn_80129E1C(arg0, 8, 0);
}
