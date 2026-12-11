/*
 * THIS FILE IS A PART OF THE ETSSOS PROJECT
 * AND IS LICENSED UNDER THE MIT LICENSE
 * 
 * SEE (LICENSE)[/LICENSE] FOR MORE INFORMATION
 *
 *
 * NAME       : kernel/scheduler.h
 * DESCRIPTION: Scheduler scheduling utilities
 */

#ifndef _ETSSOS_KERNEL_SCHEDULER_H_
#define _ETSSOS_KERNEL_SCHEDULER_H_

#include "task.h"

void                           Kernel_Scheduler_Init(void);
void                           Kernel_Scheduler_Tick(void);
void __attribute__((noreturn)) Kernel_Scheduler_Start(void);

extern Kernel_Task* Kernel_Scheduler_Current;
extern uint32_t     Kernel_Scheduler_Switched;
extern uint16_t     Kernel_Scheduler_StackFaults;

#endif /* _ETSSOS_KERNEL_SCHEDULER_H_ */
