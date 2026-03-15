#include "icmp.h"
#include <stdio.h>
#include <string.h>
#include <arpa/inet.h>
#include "ipv4.h"
#include "arp.h"
#include "ethernet.h"

typedef struct
{
    uint8_t type;
    uint8_t code;
    uint16_t checksum;
    uint32_t extendedHeader;
} __attribute__((packed)) IcmpHeader;

typedef struct
{
    IcmpHeader header;
    uint8_t payload[];
} __attribute__((packed)) IcmpPacket;

uint16_t CalculateIcmpChecksum(void const * addr, size_t size)
{
    uint16_t const *data = (uint16_t *)addr;
    uint32_t checksum = 0;
    for (size_t i = 0; i < size / sizeof(uint16_t); ++i)
    {
        checksum += ntohs(data[i]);
    }
    if (size % 2 == 1)
    {
        checksum += ((uint8_t *)addr)[size - 1] << 8;
    }
    checksum = (checksum & 0xFFFF) + (checksum >> 16);
    return ~(uint16_t)checksum;
}

void IcmpRx(IpAddress sourceIp, MemBuffer *buffer)
{
    IcmpHeader *icmpPacket = (IcmpHeader *)buffer->payload;
    if (icmpPacket->type == 8) // Echo Request
    {
        icmpPacket->type = 0; // Echo Reply
        icmpPacket->checksum = 0;
        icmpPacket->checksum = htons(CalculateIcmpChecksum((IcmpPacket const *)icmpPacket, buffer->size));
        Ipv4Tx(buffer, sourceIp, 1); // ICMP protocol number is 1
    }
}
