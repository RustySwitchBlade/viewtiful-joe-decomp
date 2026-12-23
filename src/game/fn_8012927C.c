#include "game.h"

typedef struct ReverbHi {
    u8 work[0x1D4];
    f32 coloration;
    f32 mix;
    f32 time;
    f32 damping;
    f32 preDelay;
    f32 crosstalk;
} ReverbHi;

void fn_800C2610();
extern char lbl_802060E0[];
extern char lbl_80206108[];
extern char lbl_80206130[];
extern char lbl_80206158[];
extern char lbl_80206180[];
extern char lbl_802061A8[];

void fn_8012927C(void *menu, ReverbHi *reverb, void *x, int y)
{
    fn_800C2610(x, y, 0, 1, lbl_802060E0, reverb->preDelay);
    fn_800C2610(x, y + 0xE, 0, 1, lbl_80206108, reverb->time);
    fn_800C2610(x, y + 0x1C, 0, 1, lbl_80206130, reverb->coloration);
    fn_800C2610(x, y + 0x2A, 0, 1, lbl_80206158, reverb->damping);
    fn_800C2610(x, y + 0x38, 0, 1, lbl_80206180, reverb->crosstalk);
    fn_800C2610(x, y + 0x46, 0, 1, lbl_802061A8, reverb->mix);
}
