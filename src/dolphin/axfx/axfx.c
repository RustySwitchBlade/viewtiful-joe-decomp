/* The Dolphin SDK's AXFX library, axfx.c: the memory hooks the effects allocate through.
   0x801D8F8C..0x801D8FE8. */
#include "dolphin/types.h"
#include "dolphin/os/OS.h"

static void* __AXFXAllocFunction(u32 bytes) {
    return OSAllocFromHeap(__OSCurrHeap, bytes);
}

static void __AXFXFreeFunction(void* p) {
    OSFreeToHeap(__OSCurrHeap, p);
}

void* (*__AXFXAlloc)(u32) = __AXFXAllocFunction;
void (*__AXFXFree)(void*) = __AXFXFreeFunction;

void AXFXSetHooks(void* (*alloc)(u32), void (*free)(void*)) {
    __AXFXAlloc = alloc;
    __AXFXFree = free;
}
