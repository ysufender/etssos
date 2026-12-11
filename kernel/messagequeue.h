/*
 * THIS FILE IS A PART OF THE ETSSOS PROJECT
 * AND IS LICENSED UNDER THE MIT LICENSE
 * 
 * SEE (LICENSE)[/LICENSE] FOR MORE INFORMATION
 *
 *
 * NAME       : kernel/messagequeue.h
 * DESCRIPTION: Message queue implementation for 8266
 */

#ifndef _ETSSOS_MESSAGEQUEUE_H_
#define _ETSSOS_MESSAGEQUEUE_H_

#include <stdint.h>

#include "task.h"

#include "../libc/ringbuffer.h"

typedef struct Kernel_MessageQueue {
    char const*     names[KERNEL_TASK_MAX_COUNT];
    LibC_RingBuffer rings[KERNEL_TASK_MAX_COUNT];
    uint16_t        flags;
} Kernel_MessageQueue;

int8_t           Kernel_MessageQueue_findFreeSlot();
uint8_t          Kernel_MessageQueue_New(char const* const, uint16_t const);
LibC_RingBuffer* Kernel_MessageQueue_Get(char const* const);
void             Kernel_MessageQueue_Destroy(char const* const);

#endif /* _ETSSOS_MESSAGEQUEUE_H_ */
