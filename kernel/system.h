/*
 * THIS FILE IS A PART OF THE ETSSOS PROJECT
 * AND IS LICENSED UNDER THE MIT LICENSE
 * 
 * SEE (LICENSE)[/LICENSE] FOR MORE INFORMATION
 *
 *
 * NAME       : kernel/system.h
 * DESCRIPTION: Initial task, the system itself.
 */

#ifndef _ETSSOS_KERNEL_SYSTEM_H_
#define _ETSSOS_KERNEL_SYSTEM_H_

void Kernel_System_Task(void);
void Kernel_System_Idle(void);
void Kernel_User_Main(void);

#define Kernel_System_Software_Reboot() ((void (*)(void))0x40000080)();

#endif /* _ETSSOS_KERNEL_SYSTEM_H_ */
