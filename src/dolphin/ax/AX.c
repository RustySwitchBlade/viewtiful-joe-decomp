/* The Dolphin SDK's AX library, AX.c: start-up. */
#include "dolphin/__ax.h"

const char* __AXVersion = "<< Dolphin SDK - AX\trelease build: Mar 11 2003 11:19:39 (0x2301) >>";

void AXInit(void) {
    OSRegisterVersion(__AXVersion);
    __AXInitVoiceStacks();
    __AXVPBInit();
    __AXSPBInit();
    __AXAuxInit();
    __AXClInit();
    __AXOutInit();
}
