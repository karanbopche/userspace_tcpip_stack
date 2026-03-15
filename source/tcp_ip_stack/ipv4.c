#include <string.h>
#include <arpa/inet.h>
#include <stdio.h>
#include "icmp.h"
#include "ipv4.h"
#include "arp.h"
#include "ethernet.h"
#include "mem_pool.h"

static const IpAddress myIpAddress = {{10, 0, 0, 2}};

typedef struct {
    uint8_t versionAndIhl;
    uint8_t dscpAndEcn;
    uint16_t totalLength;
    uint16_t identification;
    uint16_t flagsAndFragmentOffset;
    uint8_t ttl;
    uint8_t protocol;
    uint16_t headerChecksum;
    IpAddress sourceIp;
    IpAddress destIp;
}__attribute__((packed)) Ipv4Header;

typedef struct {
    Ipv4Header header;
    uint8_t payload[];
}__attribute__((packed)) Ipv4Packet;

uint16_t CalculateIpv4HeaderChecksum(Ipv4Header const *const header)
{
    uint16_t const *data = (uint16_t *)header;
    uint32_t checksum = 0;
    for (size_t i = 0; i < sizeof(Ipv4Header) / sizeof(uint16_t); ++i)
    {
        checksum += ntohs(data[i]);
    }
    checksum = (checksum & 0xFFFF) + (checksum >> 16);
    return ~(uint16_t)checksum;
}

void PrintHeader(Ipv4Header const *const header)
{
    printf("Header: src=%u.%u.%u.%u, dest=%u.%u.%u.%u, protocol=%u\n",
           header->sourceIp.b[0], header->sourceIp.b[1], header->sourceIp.b[2], header->sourceIp.b[3],
           header->destIp.b[0], header->destIp.b[1], header->destIp.b[2], header->destIp.b[3],
           header->protocol);
}

IpAddress GetMyIpAddress()
{
    return myIpAddress;
}

MemBuffer *Ipv4RequestTxBuffer(size_t requestedPayloadSize)
{
    MemBuffer *buffer = EthernetRequestTxBuffer(sizeof(Ipv4Header) + requestedPayloadSize);
    if(buffer == NULL)
        return NULL;
    MemBufferAddOffsetToPayload(buffer, sizeof(Ipv4Header));
    return buffer;
}

void Ipv4Rx(MemBuffer *buffer)
{
    Ipv4Header *header = (Ipv4Header *)buffer->payload;
    if (header->protocol == 1) // ICMP
    {
        MemBufferAddOffsetToPayload(buffer, sizeof(Ipv4Header));
        IcmpRx(header->sourceIp, buffer);
    }
}

void Ipv4Tx(MemBuffer *buffer, IpAddress destIp, uint8_t protocol)
{
    MemBufferAddOffsetToPayload(buffer, -sizeof(Ipv4Header));
    Ipv4Packet *packet = (Ipv4Packet *)buffer->payload;
    MacAddress destMac = GetMacAddressForIp(destIp);
    packet->header.versionAndIhl = (4 << 4) | 5;
    packet->header.dscpAndEcn = 0;
    packet->header.totalLength = htons(buffer->size);
    packet->header.identification = htons(0);
    packet->header.flagsAndFragmentOffset = htons(0);
    packet->header.ttl = 64;
    packet->header.protocol = protocol;
    packet->header.sourceIp = GetMyIpAddress();
    packet->header.destIp = destIp;
    packet->header.headerChecksum = 0;
    packet->header.headerChecksum = htons(CalculateIpv4HeaderChecksum(&packet->header));
    EthernetTx(buffer, destMac, 0x0800);
}
