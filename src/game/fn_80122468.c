#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void AIInit(void *);
void AXInit(void);
void MIXInit(void);
void AXARTInit(void);
void SYNInit(void);
void SEQInit(void);
void fn_801224C8(void);
void fn_801226DC(void);
void fn_80122610(void);
void fn_80122650(void);
void fn_8012267C(void);
void AXFXSetHooks(void (*)(void), void (*)(void));
void AXRegisterCallback(void (*)(void));

void fn_80122468(void)
{
    AIInit(0);
    AXInit();
    MIXInit();
    AXARTInit();
    SYNInit();
    SEQInit();
    fn_801224C8();
    fn_801226DC();
    AXFXSetHooks(fn_80122610, fn_80122650);
    AXRegisterCallback(fn_8012267C);
}
