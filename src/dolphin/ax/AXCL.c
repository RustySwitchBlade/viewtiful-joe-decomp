/* The Dolphin SDK's AX library, AXCL.c: builds the command list the DSP runs each frame. */
#include "dolphin/__ax.h"

static u16 __AXCommandList[2][384] ATTRIBUTE_ALIGN(32);
static u32 __AXCommandListPosition;
static u16* __AXClWrite;
static u32 __AXCommandListCycles;
static u32 __AXCompressor;
u32 __AXClMode;

u32 __AXGetCommandListCycles(void) {
    return __AXCommandListCycles;
}

u32 __AXGetCommandListAddress(void) {
    u32 address;

    address = (u32)&__AXCommandList[__AXCommandListPosition][0];
    __AXCommandListPosition++;
    __AXCommandListPosition %= 2;
    __AXClWrite = &__AXCommandList[__AXCommandListPosition][0];
    return address;
}

static inline void __AXWriteToCommandList(u16 data) {
    *__AXClWrite = data;
    __AXClWrite++;
}

void __AXNextFrame(void* sbuffer, void* buffer) {
    u32 data;
    u16* pCommandList;

    pCommandList = __AXClWrite;
    __AXCommandListCycles = 0x1A9;
    data = __AXGetStudio();
    __AXWriteToCommandList(0);
    __AXWriteToCommandList(data >> 16);
    __AXWriteToCommandList(data);
    __AXCommandListCycles += 0x2E44;
    switch (__AXClMode) {
    case 0:
        __AXWriteToCommandList(7);
        __AXWriteToCommandList((u32)sbuffer >> 16);
        __AXWriteToCommandList((u32)sbuffer);
        __AXCommandListCycles += 0x546;
        break;
    case 1:
        __AXWriteToCommandList(0x11);
        __AXWriteToCommandList((u32)sbuffer >> 16);
        __AXWriteToCommandList((u32)sbuffer);
        __AXCommandListCycles += 0x5E6;
        break;
    case 2:
        break;
    }
    data = __AXGetPBs();
    __AXWriteToCommandList(2);
    __AXWriteToCommandList(data >> 16);
    __AXWriteToCommandList(data);
    __AXWriteToCommandList(3);
    if (__AXClMode == 2) {
        __AXGetAuxAInput(&data);
        if (data) {
            __AXWriteToCommandList(0x13);
            __AXWriteToCommandList(data >> 16);
            __AXWriteToCommandList(data);
            __AXGetAuxAInputDpl2(&data);
            __AXWriteToCommandList(data >> 16);
            __AXWriteToCommandList(data);
            __AXGetAuxAOutput(&data);
            __AXWriteToCommandList(data >> 16);
            __AXWriteToCommandList(data);
            __AXGetAuxAOutputDpl2R(&data);
            __AXWriteToCommandList(data >> 16);
            __AXWriteToCommandList(data);
            __AXGetAuxAOutputDpl2Ls(&data);
            __AXWriteToCommandList(data >> 16);
            __AXWriteToCommandList(data);
            __AXGetAuxAOutputDpl2Rs(&data);
            __AXWriteToCommandList(data >> 16);
            __AXWriteToCommandList(data);
            __AXCommandListCycles += 0xDED;
        }
        __AXWriteToCommandList(0x10);
        __AXGetAuxBForDPL2(&data);
        __AXWriteToCommandList(data >> 16);
        __AXWriteToCommandList(data);
        __AXGetAuxBOutputDPL2(&data);
        __AXWriteToCommandList(data >> 16);
        __AXWriteToCommandList(data);
        __AXCommandListCycles += 0xDED;
    } else {
        __AXGetAuxAInput(&data);
        if (data) {
            __AXWriteToCommandList(4);
            __AXWriteToCommandList(data >> 16);
            __AXWriteToCommandList(data);
            __AXGetAuxAOutput(&data);
            __AXWriteToCommandList(data >> 16);
            __AXWriteToCommandList(data);
            __AXCommandListCycles += 0xDED;
        }
        __AXGetAuxBInput(&data);
        if (data) {
            __AXWriteToCommandList(5);
            __AXCommandListCycles += 0xDED;
            __AXWriteToCommandList(data >> 16);
            __AXWriteToCommandList(data);
            __AXGetAuxBOutput(&data);
            __AXWriteToCommandList(data >> 16);
            __AXWriteToCommandList(data);
        }
    }
    if (__AXCompressor) {
        __AXWriteToCommandList(0x12);
        __AXWriteToCommandList(0x8000);
        __AXWriteToCommandList(10);
        __AXWriteToCommandList((u32)__AXCompressorTable >> 16);
        __AXWriteToCommandList((u32)__AXCompressorTable);
        __AXCommandListCycles += 0xBB8;
    }
    __AXWriteToCommandList(0xE);
    __AXWriteToCommandList((u32)sbuffer >> 16);
    __AXWriteToCommandList((u32)sbuffer);
    __AXWriteToCommandList((u32)buffer >> 16);
    __AXWriteToCommandList((u32)buffer);
    __AXCommandListCycles += 0x2710;
    __AXWriteToCommandList(0xF);
    __AXCommandListCycles += 2;
    DCFlushRange(pCommandList, 0x300);
}

void __AXClInit(void) {
    __AXClMode = 0;
    __AXCommandListPosition = 0;
    __AXClWrite = &__AXCommandList[0][0];
    __AXCompressor = 1;
}

void AXSetMode(u32 mode) {
    if (__AXClMode != mode) {
        __AXClMode = mode;
    }
}
