#include "messagequeue.h"

#include "task.h"

#include "../libc/string.h"

static Kernel_MessageQueue Kernel_MessageQueue_queue = {0};

int8_t Kernel_MessageQueue_findFreeSlot() {
    int8_t   idx   = -1;
    uint16_t flags = Kernel_MessageQueue_queue.flags;

    for (;;) {
        if (flags & 1) {
            flags >>= 1;
            continue;
        }

        ++idx;
        break;
    }

    return idx;
}

uint8_t Kernel_MessageQueue_New(char const* const name,
                                uint16_t    const size) {
    int8_t const slot = Kernel_MessageQueue_findFreeSlot();
    if (slot == -1) {
        return 0;
    }

    Kernel_MessageQueue_queue.names[slot] = name;
    Kernel_MessageQueue_queue.flags |= (1 << slot);

    LibC_RingBuffer buf;
    if (!LibC_RingBuffer_Create(&buf, size)) {
        return 0;
    }

    Kernel_MessageQueue_queue.rings[slot] = buf;
    return 1;
}

LibC_RingBuffer* Kernel_MessageQueue_Get(char const* const name) {
    for (uint8_t i = 0; i < KERNEL_TASK_MAX_COUNT; i++) {
        if (Kernel_MessageQueue_queue.flags & (1 << i)
            && strcmp(Kernel_MessageQueue_queue.names[i], name) == 0) {
            return Kernel_MessageQueue_queue.rings + i;
        }
    }

    return 0;
}

void Kernel_MessageQueue_Destroy(char const* const name) {
    for (uint8_t i = 0; i < KERNEL_TASK_MAX_COUNT; i++) {
        if (Kernel_MessageQueue_queue.flags & (1 << i)
            && strcmp(Kernel_MessageQueue_queue.names[i], name) == 0) {
            LibC_RingBuffer* const ring = Kernel_MessageQueue_queue.rings + i;
            LibC_RingBuffer_Clear(ring);
            Kernel_MessageQueue_queue.flags &= ~(1 << i);
            return;
        }
    }
}
