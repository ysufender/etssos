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

#define reboot_call(name) void (*name)(void)

void Kernel_System_Task(void);
void Kernel_System_Idle(void);
void Kernel_User_Main(void);

static reboot_call(Kernel_System_Software_Reboot) = (reboot_call())0x40000080;

#undef reboot_call

#endif /* _ETSSOS_KERNEL_SYSTEM_H_ */
