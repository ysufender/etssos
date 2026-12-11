#include "ringbuffer.h"

#include "memory.h"

uint8_t LibC_RingBuffer_Create(LibC_RingBuffer* const ctor, uint16_t const size) {
    uint8_t* const data = (uint8_t*)malloc_(size);
    if (!data) {
        return 0;
    }

    *ctor = (LibC_RingBuffer){
        .size = size,
        .data = data,
        .head = 0,
        .tail = 0,
    };

    return 1;
}

uint8_t LibC_RingBuffer_Push(LibC_RingBuffer* const ring, uint8_t const byte) {
    uint16_t const next = ring->head >= ring->size
                        ? 0
                        : ring->head + 1;

    if (next == ring->tail) {
        return 0;
    }

    ring->data[ring->head] = byte;
    ring->head = next;
    return 1;
}

uint8_t LibC_RingBuffer_Pop(LibC_RingBuffer* const ring, uint8_t* const byte) {
    if (ring->head == ring->tail) {
        return 0;
    }
    *byte = ring->data[ring->tail];
    ring->tail += ring->tail >= ring->size
               ?  -ring->tail
               : 1;
    return 1;
}

uint8_t LibC_RingBuffer_Empty(LibC_RingBuffer* const ring) {
    return ring->tail == ring->head;
}

uint8_t LibC_RingBuffer_Peek(LibC_RingBuffer* const ring, uint8_t* const byte) {
    if (ring->head == ring->tail) {
        return 0;
    }
    *byte = ring->data[ring->tail];
    return 1;
}

void LibC_RingBuffer_Clear(LibC_RingBuffer* const ring) {
    free_(ring->data);
    ring->head = ring->tail;
    ring->size = 0;
}
