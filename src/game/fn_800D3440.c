#include "game.h"

typedef struct Task {
    void *object;
    void (*update)(void *object);
    struct Task *next;
    u32 flags;
} Task;

typedef struct TaskWork {
    u8 pad0[0x4E1EC];
    Task lists[1];
} TaskWork;

#define WORK ((TaskWork *)lbl_803381B0)

void fn_800D3440(s32 from, s32 to, u32 skip, u32 want)
{
    Task *task;

    for (task = &WORK->lists[from]; task != &WORK->lists[to] && task != NULL; task = task->next) {
        if (!(task->flags & 0x10000) && task->object != NULL && !(task->flags & skip) && (task->flags & want)) {
            task->update(task->object);
        }
    }
    for (task = &WORK->lists[from]; task != &WORK->lists[to] && task != NULL; task = task->next) {
        if ((task->flags & 0x10000) && task->object != NULL && !(task->flags & skip) && (task->flags & want)) {
            task->update(task->object);
        }
    }
}
