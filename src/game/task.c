/*
 * Task scheduler: up to TASK_COUNT game tasks, each on its own OS thread. main() runs the
 * scheduler (fn_800E31E4) once per frame; a task hands control back by sending a message
 * and sleeping, switching state or exiting. The file name is a guess.
 */
#include "task.h"

void GXSetCurrentGXThread(void);
int printf(const char* fmt, ...);

/* Declared extern for now: they stay in the original .bss/.sbss data until this file's
   share of those sections is known (mwld rejects ProDG's common symbols for them). */
extern Task lbl_802C1340[TASK_COUNT];
extern u8 lbl_802C2020[TASK_COUNT][TASK_STACK_SIZE];
extern OSMessageQueue lbl_802C6020;
extern OSMessage lbl_802C6040[4];
extern Task* lbl_803381CC;   /* task currently being run by the scheduler */
extern TaskFunc lbl_803381D0; /* state function the next started task runs */

/* Set up the task table and the scheduler's message queue */
void fn_800E3164(void) {
    int i;

    OSInitMessageQueue(&lbl_802C6020, lbl_802C6040, 4);
    for (i = 0; i < TASK_COUNT; i++) {
        lbl_802C1340[i].stackTop = lbl_802C2020[i + 1];
        lbl_802C1340[i].state = TASK_FREE;
        OSInitThreadQueue(&lbl_802C1340[i].sleepQueue);
    }
}

/* Scheduler: start new tasks and wake sleeping ones, waiting for each to yield */
void fn_800E31E4(void) {
    OSMessage msg;

    for (lbl_803381CC = lbl_802C1340; lbl_803381CC < &lbl_802C1340[TASK_COUNT]; lbl_803381CC++) {
        switch (lbl_803381CC->state) {
        case TASK_START:
            OSCreateThread(&lbl_803381CC->thread, lbl_803381CC->entry, lbl_803381CC->param,
                           lbl_803381CC->stackTop, TASK_STACK_SIZE, 16, 1);
            lbl_803381CC->state = TASK_RUNNING;
            OSResumeThread(&lbl_803381CC->thread);
            OSReceiveMessage(&lbl_802C6020, &msg, OS_MESSAGE_BLOCK);
            break;
        case TASK_SLEEPING:
            if (--lbl_803381CC->sleep == 0) {
                lbl_803381CC->state = TASK_RUNNING;
                OSWakeupThread(&lbl_803381CC->sleepQueue);
                OSReceiveMessage(&lbl_802C6020, &msg, OS_MESSAGE_BLOCK);
            }
            break;
        }
    }
}

/* Thread entry for every task */
void* fn_800E32D0(void* param) {
    GXSetCurrentGXThread();
    lbl_803381D0();
}

/* Start `func` in task `slot` on the next scheduler pass */
void fn_800E32FC(int slot, TaskFunc func) {
    Task* t = &lbl_802C1340[slot];
    lbl_803381D0 = func;
    t->entry = fn_800E32D0;
    t->state = TASK_START;
    t->param = 0;
}

/* Yield for `frames` scheduler passes */
void fn_800E3330(s32 frames) {
    lbl_803381CC->sleep = frames;
    lbl_803381CC->state = TASK_SLEEPING;
    OSSendMessage(&lbl_802C6020, "Hi!", OS_MESSAGE_NOBLOCK);
    OSSleepThread(&lbl_803381CC->sleepQueue);
}

/* Restart the current task in state `next` */
void fn_800E3380(TaskFunc next) {
    lbl_803381CC->entry = (void* (*)(void*))next;
    lbl_803381CC->state = TASK_START;
    OSSendMessage(&lbl_802C6020, "Hi!", OS_MESSAGE_NOBLOCK);
    OSExitThread(&lbl_803381CC->thread);
}

/* End the current task */
void fn_800E33D0(void) {
    lbl_803381CC->state = TASK_FREE;
    OSSendMessage(&lbl_802C6020, "Hi!", OS_MESSAGE_NOBLOCK);
    OSExitThread(&lbl_803381CC->thread);
}

/* Stop task `slot` from outside */
void fn_800E341C(int slot) {
    Task* t = &lbl_802C1340[slot];
    if (t->state != TASK_FREE) {
        printf("Kill %d:%d\n", slot, t->state);
        if (t->state != TASK_START) {
            OSCancelThread(&t->thread);
        }
        t->state = TASK_FREE;
    }
}
