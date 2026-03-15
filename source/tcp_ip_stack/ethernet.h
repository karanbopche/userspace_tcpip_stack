#pragma once

#include <stdint.h>
#include <string.h>
#include "mem_pool.h"


typedef struct
{
    uint8_t b[6];
} MacAddress;

MemBuffer *EthernetRequestTxBuffer(size_t requestedSize);
void EthernetRx(MemBuffer *buffer);
void EthernetTx(MemBuffer *buffer, MacAddress destMac, uint16_t ethernetType);
MacAddress GetMyMacAddress();
