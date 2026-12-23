#ifndef TASK_H
#define TASK_H

#include "dolphin_os.h"

/* Cooperative game tasks, each running on its own OS thread (see src/game/task.c). */

typedef void (*TaskFunc)(void);

enum {
    TASK_FREE = 0,
    TASK_START = 1,    /* created on the next scheduler pass */
    TASK_RUNNING = 2,
    TASK_SLEEPING = 3, /* woken after `sleep` scheduler passes */
};

#define TASK_COUNT 4
#define TASK_STACK_SIZE 0x1000

typedef struct Task {
    void* stackTop;            /* 0x0 */
    s32 state;                 /* 0x4 */
    s32 sleep;                 /* 0x8 */
    void* (*entry)(void*);     /* 0xC */
    void* param;               /* 0x10 */
    u8 pad14[4];
    OSThread thread;           /* 0x18 */
    OSThreadQueue sleepQueue;  /* 0x330 */
} Task;                        /* 0x338 */

void fn_800E3164(void);
void fn_800E31E4(void);
void fn_800E32FC(int slot, TaskFunc func);
void fn_800E3330(s32 frames);
void fn_800E3380(TaskFunc next);
void fn_800E33D0(void);
void fn_800E341C(int slot);

#endif
