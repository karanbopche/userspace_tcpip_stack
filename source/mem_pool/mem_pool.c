
#include "mem_pool.h"
#include <stdlib.h>
#include <stdbool.h>

MemBuffer memPool[MEM_POOL_SIZE];

static MemBuffer *GetFreeMemBuffer()
{
    for (size_t i = 0; i < MEM_POOL_SIZE; ++i)
    {
        if (memPool[i].payload == NULL)
        {
            memPool[i].payload = memPool[i].head;
            return &memPool[i];
        }
    }
    return NULL;
}

static MemBuffer *MemBufferAllocate(size_t requestedSize)
{
    MemBuffer *buffer = GetFreeMemBuffer();
    if (buffer != NULL)
    {
        buffer->payload = buffer->head;
        buffer->size = requestedSize > MEM_BUFFER_SIZE ? MEM_BUFFER_SIZE : requestedSize;
        buffer->capacity = MEM_BUFFER_SIZE;
        buffer->next = NULL;
    }
    return buffer;
}

static MemBuffer *MemBufferChainAllocate(MemBuffer *buffer, size_t requestedSize)
{
    while (buffer != NULL && requestedSize > 0)
    {
        MemBuffer *nextBuffer = MemBufferAllocate(requestedSize);
        if (nextBuffer == NULL)
        {
            return NULL;
        }
        buffer->next = nextBuffer;
        buffer = nextBuffer;
    }
    return buffer;
}

void MemPoolFree(MemBuffer *buffer)
{
    do
    {
        buffer->payload = NULL;
        buffer->size = 0;
        buffer = buffer->next;
    } while (buffer != NULL);
}

MemBuffer *MemPoolAllocateBuffer(size_t requestedSize)
{
    MemBuffer *bufferBegin = MemBufferAllocate(requestedSize);
    if (bufferBegin == NULL)
        return NULL;
    if (requestedSize > bufferBegin->size)
    {
        if (MemBufferChainAllocate(bufferBegin, requestedSize - bufferBegin->size) == NULL)
        {
            MemPoolFree(bufferBegin);
            return NULL;
        }
    }
    return bufferBegin;
}
