#ifndef DOLPHIN_OS_H
#define DOLPHIN_OS_H

/* Minimal Dolphin OS declarations for ProDG-compiled game code. The full SDK headers in
   include/dolphin are CodeWarrior-oriented, so game code uses these instead. */

#include "types.h"

typedef void* OSMessage;

typedef struct OSThreadQueue {
    struct OSThread* head;
    struct OSThread* tail;
} OSThreadQueue;

typedef struct OSThread {
    u8 data[0x318];
} OSThread;

typedef struct OSMessageQueue {
    u8 data[0x20];
} OSMessageQueue;

#define OS_MESSAGE_NOBLOCK 0
#define OS_MESSAGE_BLOCK 1

void OSInitMessageQueue(OSMessageQueue* mq, OSMessage* msgArray, s32 msgCount);
BOOL OSSendMessage(OSMessageQueue* mq, OSMessage msg, s32 flags);
BOOL OSReceiveMessage(OSMessageQueue* mq, OSMessage* msg, s32 flags);

void OSInitThreadQueue(OSThreadQueue* queue);
BOOL OSCreateThread(OSThread* thread, void* (*func)(void*), void* param, void* stack, u32 stackSize,
                    s32 priority, u16 attr);
s32 OSResumeThread(OSThread* thread);
void OSExitThread(void* val);
void OSCancelThread(OSThread* thread);
void OSSleepThread(OSThreadQueue* queue);
void OSWakeupThread(OSThreadQueue* queue);

#endif
