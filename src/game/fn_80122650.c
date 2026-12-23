#include "game.h"
extern volatile s32 __OSCurrHeap;
void OSFreeToHeap(s32 handle, void* ptr);
void fn_80122650(void* ptr) {
    OSFreeToHeap(__OSCurrHeap, ptr);
}
