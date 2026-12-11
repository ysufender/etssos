#include "scheduler.h"

#include "task.h"
#include "timer.h"

Kernel_Task* Kernel_Scheduler_Current  = 0;
uint32_t     Kernel_Scheduler_Switched = 0;
uint16_t     Kernel_Scheduler_StackFaults = 0;

Kernel_Timer* Kernel_Scheduler_Timer;

void Kernel_Scheduler_Init(void) {
    Kernel_Scheduler_Timer = Kernel_Timer_Create(Kernel_Timer_Mode_Milliseconds, 1, Kernel_Scheduler_Tick);
    Kernel_Scheduler_Timer->flags = KERNEL_TIMER_FLAGS_RELOAD
                                  | KERNEL_TIMER_FLAGS_ACTIVE;
    Kernel_Scheduler_Current = 0;
}

void Kernel_Scheduler_Tick(void) {
    Kernel_Scheduler_Switched = 0;

    if (Kernel_Scheduler_Current
        && Kernel_Scheduler_Current->state == KERNEL_TASK_RUNNING) {
        Kernel_Task* const cur = Kernel_Scheduler_Current;
        uint8_t bad = cur->sp < cur->bp + KERNEL_TASK_CANARY_WORDS;
        for (uint8_t i = 0; !bad && i < KERNEL_TASK_CANARY_WORDS; i++) {
            bad = cur->bp[i] != KERNEL_TASK_CANARY;
        }
        if (bad) {
            Kernel_Scheduler_StackFaults |= (uint16_t)(1u << cur->pid);
            cur->state = KERNEL_TASK_TERMINATED;
        }
    }

    if (Kernel_Task_Count == 1) {
        return;
    }

    Kernel_Task* next = 0;
    uint8_t const start = Kernel_Scheduler_Current
                        ? Kernel_Scheduler_Current->pid
                        : Kernel_Task_Count - 1;

    for (uint8_t i = 1; i <= Kernel_Task_Count; i++) {
        Kernel_Task* const task = &Kernel_Task_Pool[(start + i) % Kernel_Task_Count];

        if (task->state == KERNEL_TASK_SLEEPING
            && Kernel_Timer_Ticks >= task->wakeTick) {
            task->wakeTick = 0;
            task->state = KERNEL_TASK_READY;
        }

        if ((task->state == KERNEL_TASK_READY || task->state == KERNEL_TASK_RUNNING)
            && (!next || task->priority > next->priority)) {
            next = task;
        }
    }

    if (!next || next == Kernel_Scheduler_Current) {
        return;
    }

    if (Kernel_Scheduler_Current &&
        Kernel_Scheduler_Current->state == KERNEL_TASK_RUNNING) {
        Kernel_Scheduler_Current->state = KERNEL_TASK_READY;
    }

    next->state = KERNEL_TASK_RUNNING;
    Kernel_Scheduler_Current = next;
    Kernel_Scheduler_Switched = 1;
}
