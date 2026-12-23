#include "game.h"

/* The text buffer at 0x80263680 and the values behind it; only the fields used here have names. */
typedef struct TextBuffer {
    char text[0x1000];
    u16 value1000;
    u16 value1002;
    u8 pad1004[2];
    u16 value1006;
} TextBuffer;

extern TextBuffer lbl_80263680;
extern u8 lbl_8026468D[];
extern u8 *lbl_80264710[][128];
extern u8 *lbl_80338184;

/* Stores a text record at lbl_80338184 and its address in the first free entry of the current list of 128: the low and
   high bytes of value1000 and value1002, the low byte of value1006, x, y, and the text with its terminator.
   Does nothing if the list is full. */
void fn_800C3294(s32 x, s32 y, char *text)
{
    u8 *p = NULL;
    s32 i = 0;

    do {
        if (lbl_80264710[lbl_8026468D[0]][i] == NULL) {
            p = lbl_80338184;
            lbl_80264710[lbl_8026468D[0]][i] = p;
            break;
        }
    } while (++i < 128);
    if (p != NULL) {
        p[0] = lbl_80263680.value1000;
        p[1] = lbl_80263680.value1000 >> 8;
        p[2] = lbl_80263680.value1002;
        p[3] = lbl_80263680.value1002 >> 8;
        p[4] = lbl_80263680.value1006;
        p[5] = x;
        p[6] = y;
        p += 7;
        while (*text != 0) {
            *p++ = *text++;
        }
        *p = 0;
        lbl_80338184 = p + 1;
    }
}
