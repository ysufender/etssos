#include "../kernel/task.h"
#include "../kernel/messagequeue.h"

#include "../os/shell.h"
#include "../os/protector.h"

void Kernel_User_Main(void) {
    Kernel_Task_Create("shellt", OS_Shell, 254, Kernel_IO_Uart);
    Kernel_Task_Create("protectt", OS_Protector, 254, Kernel_IO_Uart);

    if (Kernel_MessageQueue_New("user_data", 64)) {
        for (LibC_RingBuffer* ring; (ring = Kernel_MessageQueue_Get("user_data"));) {
            uint8_t data;
            if (LibC_RingBuffer_Pop(ring, &data)) {
                Kernel_IO_PutChar(data);
            }
        }
    }
    Kernel_MessageQueue_Destroy("user_data");

    Kernel_Task_Exit();
}
