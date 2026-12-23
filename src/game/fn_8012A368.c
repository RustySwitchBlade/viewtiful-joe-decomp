#include "game.h"

typedef struct VoiceWork {
    u8 pad[0x52444];
    s32 voice;
} VoiceWork;
typedef struct VoicePath { char s[18]; } VoicePath;

extern VoicePath lbl_80206520;
extern char lbl_8030BA80[];
s32 fn_80123C44(s32, u16, char *);
s32 fn_80123FD8(s32, s32, s32);
void fn_80124064(s32, s32, s32, s32);
s32 fn_8012426C(s32);
void fn_800E3330(s32);

void fn_8012A368(s32 id)
{
    Game *game = lbl_803381B0;
    s32 voice;
    s32 status;

    if (((VoiceWork *)game)->voice == 0) {
        *(VoicePath *)lbl_8030BA80 = lbl_80206520;
        lbl_8030BA80[9] = *((u8 *)game + 0xC8C) + '0';
        lbl_8030BA80[8] = *((u8 *)game + 0x160) + '0';
        voice = fn_80123C44(1, id, lbl_8030BA80);
        ((VoiceWork *)lbl_803381B0)->voice = voice;
        fn_80123FD8(voice, 0x800, 2);
        fn_80124064(voice, 1, 0, 0);
    }
    while (!((status = fn_8012426C(((VoiceWork *)lbl_803381B0)->voice)) & 2) && status != -1) {
        fn_800E3330(1);
    }
    fn_80124064(((VoiceWork *)lbl_803381B0)->voice, 2, 0, 0);
}
