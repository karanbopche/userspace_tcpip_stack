#include <stdio.h>
#include <unistd.h>
#include "tap.h"
#include "ethernet.h"
#include "mem_pool.h"

int main()
{
    const int tunFd = TapOpen("tap0");
    if (tunFd < 0)
        return 1;
    while (1)
    {
        printf("Waiting for packets...\n");
        MemBuffer *buffer = MemPoolAllocateBuffer(1600);
        if (buffer == NULL)
        {
            perror("MemPoolAllocateBuffer failed");
            continue;
        }
        const int nread = TapRead(buffer->payload, buffer->capacity);
        if(nread < 0)
        {
            perror("TapRead");
            continue;
        }
        buffer->size = nread;
        EthernetRx(buffer);
        MemPoolFree(buffer);
    }
    TapClose();
    return 0;
}