#pragma once

#include <stdint.h>
#include "mem_pool.h"


typedef struct {
    uint8_t b[4];
}IpAddress;



IpAddress GetMyIpAddress();
void Ipv4Rx(MemBuffer *buffer);
MemBuffer *Ipv4RequestTxBuffer(size_t requestedPayloadSize);
void Ipv4Tx(MemBuffer *buffer, IpAddress destIp, uint8_t protocol);
