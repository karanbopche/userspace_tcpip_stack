#pragma once

#include <stdint.h>
#include <stddef.h>


#define MEM_POOL_SIZE 50
#define MEM_BUFFER_SIZE 1600


typedef struct MemBuffer_Tag{
    uint8_t *payload;
    size_t size;
    size_t capacity;
    struct MemBuffer_Tag *next;
    uint8_t head[MEM_BUFFER_SIZE];
} MemBuffer;

static inline void MemBufferAddOffsetToPayload(MemBuffer *buffer, size_t offset)
{
    buffer->payload += offset;
    buffer->size -= offset;
}

MemBuffer *MemPoolAllocateBuffer(size_t requestedSize);
void MemPoolFree(MemBuffer *buffer);

