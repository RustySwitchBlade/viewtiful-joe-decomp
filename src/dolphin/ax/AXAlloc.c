/* The Dolphin SDK's AX library, AXAlloc.c: the voice stacks, one per priority, and the
   stack of voices whose callbacks are owed. */
#include "dolphin/__ax.h"

static AXVPB* __AXStackHead[AX_PRIORITY_STACKS];
static AXVPB* __AXStackTail[AX_PRIORITY_STACKS];
static AXVPB* __AXCallbackStack;

AXVPB* __AXGetStackHead(u32 priority) {
    return __AXStackHead[priority];
}

void __AXServiceCallbackStack(void) {
    AXVPB* p;

    for (p = __AXPopCallbackStack(); p; p = __AXPopCallbackStack()) {
        if (p->priority) {
            if (p->callback) {
                p->callback(p);
            }
            __AXRemoveFromStack(p);
            __AXPushFreeStack(p);
        }
    }
}

void __AXInitVoiceStacks(void) {
    u32 i;

    __AXCallbackStack = NULL;
    for (i = 0; i < AX_PRIORITY_STACKS; i++) {
        __AXStackHead[i] = __AXStackTail[i] = NULL;
    }
}

void __AXPushFreeStack(AXVPB* p) {
    p->next = __AXStackHead[0];
    __AXStackHead[0] = p;
    p->priority = 0;
}

static AXVPB* __AXPopFreeStack(void) {
    AXVPB* p;

    p = __AXStackHead[0];
    if (p) {
        __AXStackHead[0] = p->next;
    }
    return p;
}

void __AXPushCallbackStack(AXVPB* p) {
    p->next1 = __AXCallbackStack;
    __AXCallbackStack = p;
}

AXVPB* __AXPopCallbackStack(void) {
    AXVPB* p;

    p = __AXCallbackStack;
    if (p) {
        __AXCallbackStack = p->next1;
    }
    return p;
}

void __AXRemoveFromStack(AXVPB* p) {
    u32 i;
    AXVPB* head;
    AXVPB* tail;

    i = p->priority;
    head = __AXStackHead[i];
    tail = __AXStackTail[i];
    if (head == tail) {
        __AXStackHead[i] = __AXStackTail[i] = NULL;
        return;
    }
    if (p == head) {
        __AXStackHead[i] = p->next;
        __AXStackHead[i]->prev = NULL;
        return;
    }
    if (p == tail) {
        __AXStackTail[i] = p->prev;
        __AXStackTail[i]->next = NULL;
        return;
    }
    head = p->prev;
    tail = p->next;
    head->next = tail;
    tail->prev = head;
}

static void __AXPushStackHead(AXVPB* p, u32 priority) {
    p->next = __AXStackHead[priority];
    p->prev = NULL;
    if (p->next) {
        __AXStackHead[priority]->prev = p;
        __AXStackHead[priority] = p;
    } else {
        __AXStackTail[priority] = p;
        __AXStackHead[priority] = p;
    }
    p->priority = priority;
}

static AXVPB* __AXPopStackFromBottom(u32 priority) {
    AXVPB* p;

    p = NULL;
    if (__AXStackHead[priority]) {
        if (__AXStackHead[priority] == __AXStackTail[priority]) {
            p = __AXStackHead[priority];
            __AXStackHead[priority] = __AXStackTail[priority] = NULL;
        } else if (__AXStackTail[priority]) {
            p = __AXStackTail[priority];
            __AXStackTail[priority] = p->prev;
            __AXStackTail[priority]->next = NULL;
        }
    }
    return p;
}

void AXFreeVoice(AXVPB* p) {
    BOOL old;

    old = OSDisableInterrupts();
    __AXRemoveFromStack(p);
    if (p->pb.state == 1) {
        p->depop = 1;
    }
    __AXSetPBDefault(p);
    __AXPushFreeStack(p);
    OSRestoreInterrupts(old);
}

AXVPB* AXAcquireVoice(u32 priority, void (*callback)(void*), u32 userContext) {
    BOOL old;
    AXVPB* p;
    u32 i;

    old = OSDisableInterrupts();
    p = __AXPopFreeStack();
    if (p == NULL) {
        for (i = 1; i < priority; i++) {
            p = __AXPopStackFromBottom(i);
            if (p) {
                if (p->pb.state == 1) {
                    p->depop = 1;
                }
                if (p->callback) {
                    p->callback(p);
                }
                break;
            }
        }
    }
    if (p) {
        __AXPushStackHead(p, priority);
        p->callback = callback;
        p->userContext = userContext;
        __AXSetPBDefault(p);
    }
    OSRestoreInterrupts(old);
    return p;
}

void AXSetVoicePriority(AXVPB* p, u32 priority) {
    BOOL old;

    old = OSDisableInterrupts();
    __AXRemoveFromStack(p);
    __AXPushStackHead(p, priority);
    OSRestoreInterrupts(old);
}
