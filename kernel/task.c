#include "task.h"

#include "error.h"
#include "interrupt.h"
#include "io.h"
#include "scheduler.h"
#include "timer.h"

extern uint32_t max(uint32_t const, uint32_t const);

char const* const Kernel_Task_Status_String[]  = {
    "Ready", "Running", "Blocked", "Sleeping", "Terminated"
};

Kernel_Task Kernel_Task_Pool[KERNEL_TASK_MAX_COUNT] = { 0 };
uint8_t     Kernel_Task_Count                       = 0;

static uint32_t __attribute__((aligned(16))) Kernel_Task_Stacks[KERNEL_TASK_MAX_COUNT][KERNEL_TASK_STACK_SIZE / 4] = {0};

Kernel_Task* Kernel_Task_Create(char const*       const name,
                                Kernel_Task_Entry const callback,
                                uint8_t           const priority,
                                Kernel_IO         const io) {
    if (Kernel_Task_Count >= KERNEL_TASK_MAX_COUNT) {
        THROW(Kernel_Error_StackOverflow);
    }

    uint32_t *const frame = &Kernel_Task_Stacks[Kernel_Task_Count][KERNEL_TASK_STACK_SIZE / 4 - 20];

    frame[0]  = (uint32_t)(uintptr_t)Kernel_Task_Exit;
    for (uint8_t i = 1; i <= 14; i++) frame[i] = 0;
    frame[15] = (uint32_t)(uintptr_t)callback;
    for (uint8_t i = 16; i < 20; i++) frame[i] = 0;

    Kernel_Task* const task = &Kernel_Task_Pool[Kernel_Task_Count];
    for (uint8_t i = 0; i < KERNEL_TASK_CANARY_WORDS; i++) {
        Kernel_Task_Stacks[Kernel_Task_Count][i] = KERNEL_TASK_CANARY;
    }

    task->sp        = frame;
    task->bp        = Kernel_Task_Stacks[Kernel_Task_Count];
    task->stackSize = KERNEL_TASK_STACK_SIZE;
    task->wakeTick  = 0;
    task->priority  = priority;
    task->state     = KERNEL_TASK_READY;
    task->name[15]  = '\0';
    for (uint8_t i = 0; name[i] && i < 15; i++) {
        task->name[i] = name[i];
    }
    task->io = io;
    task->pid = Kernel_Task_Count++;

    return task;
}

void __attribute__((noreturn)) Kernel_Task_Terminate(Kernel_Task* const task) {
    task->state = KERNEL_TASK_TERMINATED;
    Kernel_Task_Yield();
    Kernel_Task_Idle();
}

void Kernel_Task_Sleep(Kernel_Timer_Mode const mode, uint32_t const amount) {
    uint32_t const ps = Kernel_Interrupt_Disable();
    Kernel_Scheduler_Current->state    = KERNEL_TASK_SLEEPING;
    Kernel_Scheduler_Current->wakeTick = Kernel_Timer_Ticks
                                       + (amount
                                          * (mode == Kernel_Timer_Mode_Seconds
                                          ? 1000
                                          : 1));
    Kernel_Interrupt_Restore(ps);

    while (Kernel_Scheduler_Current->state == KERNEL_TASK_SLEEPING) Kernel_Task_Yield();
}

void Kernel_Task_Yield(void) {
    extern Kernel_Timer* Kernel_Scheduler_Timer;
    Kernel_Scheduler_Timer->counter = Kernel_Scheduler_Timer->alarm;
    __asm__ volatile ( "waiti 0" ::: "memory" );
}

void __attribute__((noreturn)) Kernel_Task_Idle(void) {
    while (1) {
        __asm__ volatile ( "waiti 0" ::: "memory" );
    }
}

void __attribute__((noreturn)) Kernel_Task_Exit() {
    Kernel_Scheduler_Current->state = KERNEL_TASK_TERMINATED;
    Kernel_Task_Yield();
    Kernel_Task_Idle();
}

void Kernel_Task_Kill(uint32_t const pid) {
    if (Kernel_Scheduler_Current->priority >= Kernel_Task_Pool[pid].priority) {
        Kernel_Task_Pool[pid].state = KERNEL_TASK_TERMINATED;

        if (Kernel_Scheduler_Current == &Kernel_Task_Pool[pid]) {
            Kernel_Task_Yield();
            Kernel_Task_Idle();
        }
    }
}

void Kernel_Task_Join(Kernel_Task* const task) {
    while (task->state != KERNEL_TASK_TERMINATED) Kernel_Task_Yield();
    Kernel_Task_Exit();
}
