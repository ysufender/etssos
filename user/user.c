#include "../kernel/task.h"

#include "../os/shell.h"
#include "../os/protector.h"

void Kernel_User_Main(void) {
    Kernel_Task_Create("shellt", OS_Shell, 254, Kernel_IO_Uart);
    Kernel_Task_Create("protectt", OS_Protector, 254, Kernel_IO_Uart);

    Kernel_Task_Exit();
}
