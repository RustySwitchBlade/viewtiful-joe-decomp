/* The Dolphin SDK's OS library, OSMutex.c. The game's binary contains one function of it:
   the one that releases every mutex a dying thread still holds. */
#include "dolphin/os/OS.h"
#include "dolphin/os/OSMutex.h"

void __OSUnlockAllMutex(OSThread* thread) {
    OSMutex* mutex;

    while (thread->owned_mutexes.head) {
        OSMutex* next;

        mutex = thread->owned_mutexes.head;
        next = mutex->link.next;
        if (next == NULL) {
            thread->owned_mutexes.tail = NULL;
        } else {
            next->link.prev = NULL;
        }
        thread->owned_mutexes.head = next;
        mutex->count = 0;
        mutex->thread = NULL;
        OSWakeupThread(&mutex->queue);
    }
}
