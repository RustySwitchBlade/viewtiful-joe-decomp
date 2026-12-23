#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

extern u8 lbl_802D95C0[];
void fn_80121D4C(void);
s32 fn_80126698(void *);
void fn_80120B54(void *);
void fn_80120ED4(void *);
void fn_80122110(void);

void fn_80120B00(void)
{
    void *state = lbl_802D95C0;
    fn_80121D4C();
    if (fn_80126698(state) == 0) {
        fn_80120B54(state);
        fn_80120ED4(state);
    }
    fn_80122110();
}
