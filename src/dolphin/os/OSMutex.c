/* dolphin/os/OSMutex.c: 0x800FAC1C-0x800FB014. Imported from Gauntlet Dark Legacy, source by sabishii-bit's decomp (dolphin/os/OSMutex.c), names as in this project. */
#include <dolphin/os.h>

#define ENQUEUE_MUTEX(mutex, queue, link)       \
    do {                                        \
        struct OSMutex* __prev = (queue)->tail; \
        if (__prev == NULL) {                   \
            (queue)->head = (mutex);            \
        } else {                                \
            __prev->link.next = (mutex);        \
        }                                       \
        (mutex)->link.prev = __prev;            \
        (mutex)->link.next = 0;                 \
        (queue)->tail = (mutex);                \
    } while (0);

#define DEQUEUE_MUTEX(mutex, queue, link)            \
    do {                                             \
        struct OSMutex* __next = (mutex)->link.next; \
        struct OSMutex* __prev = (mutex)->link.prev; \
        if (__next == NULL) {                        \
            (queue)->tail = __prev;                  \
        } else {                                     \
            __next->link.prev = __prev;              \
        }                                            \
        if (__prev == NULL) {                        \
            (queue)->head = __next;                  \
        } else {                                     \
            __prev->link.next = __next;              \
        }                                            \
    } while (0);

#define DEQUEUE_HEAD(mutex, queue, link)           \
    do {                                           \
        struct OSMutex* __next = mutex->link.next; \
        if (__next == NULL) {                      \
            (queue)->tail = 0;                     \
        } else {                                   \
            __next->link.prev = 0;                 \
        }                                          \
        (queue)->head = __next;                    \
    } while (0);

void OSInitMutex(struct OSMutex* mutex) {
    OSInitThreadQueue(&mutex->queue);
    mutex->thread = 0;
    mutex->count = 0;
}

void OSLockMutex(struct OSMutex* mutex) {
    int enabled = OSDisableInterrupts();
    struct OSThread* currentThread = OSGetCurrentThread();

    while (1) {
        struct OSThread* ownerThread = mutex->thread;
        if (ownerThread == 0) {
            mutex->thread = currentThread;
            mutex->count++;
            ENQUEUE_MUTEX(mutex, &currentThread->queueMutex, link);
            break;
        } else if (ownerThread == currentThread) {
            mutex->count++;
            break;
        } else {
            currentThread->mutex = mutex;
            __OSPromoteThread(mutex->thread, currentThread->priority);
            OSSleepThread(&mutex->queue);
            currentThread->mutex = NULL;
        }
    }
    OSRestoreInterrupts(enabled);
}

void OSUnlockMutex(struct OSMutex* mutex) {
    int enabled = OSDisableInterrupts();
    struct OSThread* currentThread = OSGetCurrentThread();

    if (mutex->thread == currentThread) {
        if (!--mutex->count) {
            DEQUEUE_MUTEX(mutex, &currentThread->queueMutex, link);
            mutex->thread = 0;

            if (currentThread->priority < currentThread->base) {
                currentThread->priority = __OSGetEffectivePriority(currentThread);
            }
            OSWakeupThread(&mutex->queue);
        }
    }
    OSRestoreInterrupts(enabled);
}

void __OSUnlockAllMutex(struct OSThread* thread) {
    struct OSMutex* mutex;

    while (thread->queueMutex.head) {
        mutex = thread->queueMutex.head;
        DEQUEUE_HEAD(mutex, &thread->queueMutex, link);
        mutex->count = 0;
        mutex->thread = 0;
        OSWakeupThread(&mutex->queue);
    }
}

void OSInitCond(struct OSCond* cond) {
    OSInitThreadQueue(&cond->queue);
}

void OSWaitCond(struct OSCond* cond, struct OSMutex* mutex) {
    int enabled = OSDisableInterrupts();
    struct OSThread* currentThread = OSGetCurrentThread();

    if (mutex->thread == currentThread) {
        long count = mutex->count;
        mutex->count = 0;
        DEQUEUE_MUTEX(mutex, &currentThread->queueMutex, link);
        mutex->thread = 0;
        if (currentThread->priority < currentThread->base) {
            currentThread->priority = __OSGetEffectivePriority(currentThread);
        }
        OSDisableScheduler();
        OSWakeupThread(&mutex->queue);
        OSEnableScheduler();
        OSSleepThread(&cond->queue);
        OSLockMutex(mutex);
        mutex->count = count;
    }
    OSRestoreInterrupts(enabled);
}

void OSSignalCond(struct OSCond* cond) {
    OSWakeupThread(&cond->queue);
}

BOOL __OSCheckMutex(OSMutex* mutex) {
    OSThread* thread;
    OSThreadQueue* queue;
    OSPriority priority = 0;

    queue = &mutex->queue;
    if (!(queue->head == NULL || queue->head->link.prev == NULL)) {
        return FALSE;
    }
    if (!(queue->tail == NULL || queue->tail->link.next == NULL)) {
        return FALSE;
    }
    for (thread = queue->head; thread; thread = thread->link.next) {
        if (!(thread->link.next == NULL || thread == thread->link.next->link.prev)) {
            return FALSE;
        }
        if (!(thread->link.prev == NULL || thread == thread->link.prev->link.next)) {
            return FALSE;
        }
        if (thread->state != OS_THREAD_STATE_WAITING) {
            return FALSE;
        }
        if (thread->priority < priority) {
            return FALSE;
        }
        priority = thread->priority;
    }
    if (mutex->thread) {
        if (mutex->count <= 0) {
            return FALSE;
        }
    } else {
        if (0 != mutex->count) {
            return FALSE;
        }
    }
    return TRUE;
}

BOOL __OSCheckDeadLock(OSThread* thread) {
    OSMutex* mutex;

    mutex = thread->mutex;
    while (mutex && mutex->thread) {
        if (mutex->thread == thread) {
            return TRUE;
        }
        mutex = mutex->thread->mutex;
    }
    return FALSE;
}

BOOL __OSCheckMutexes(OSThread* thread) {
    OSMutex* mutex;

    for (mutex = thread->queueMutex.head; mutex; mutex = mutex->link.next) {
        if (mutex->thread != thread) {
            return FALSE;
        }
        if (!__OSCheckMutex(mutex)) {
            return FALSE;
        }
    }
    return TRUE;
}
