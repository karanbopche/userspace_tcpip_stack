#include <stdio.h>
#include <arpa/inet.h>
#include "ethernet.h"
#include "arp.h"
#include "tap.h"
#include "ipv4.h"

typedef struct
{
    MacAddress destMac;
    MacAddress srcMac;
    uint16_t ethernetType;
} __attribute__((packed)) EthernetHeader;

typedef struct
{
    EthernetHeader header;
    uint8_t payload[1600];
} __attribute__((packed)) EthernetFrame;

static MacAddress myMac = {{0x52, 0x54, 0x00, 0x12, 0x34, 0x56}};

MacAddress GetMyMacAddress()
{
    return myMac;
}

MemBuffer *EthernetRequestTxBuffer(size_t requestedSize)
{
    MemBuffer *buffer = MemPoolAllocateBuffer(sizeof(EthernetHeader) + requestedSize);
    if (buffer == NULL)
        return NULL;
    MemBufferAddOffsetToPayload(buffer, sizeof(EthernetHeader));
    return buffer;
}

void EthernetRx(MemBuffer *buffer)
{
    EthernetHeader *header = (EthernetHeader*)buffer->payload;
    const uint16_t ethernetType = ntohs(header->ethernetType);

    MemBufferAddOffsetToPayload(buffer, sizeof(EthernetHeader));

    if (ethernetType == 0x0806)
    {
        ArpRx(buffer);
    }
    else if(ethernetType == 0x0800)
    {
        Ipv4Rx(buffer);
    }
    else
    {
        printf("Unknown Ethernet type: 0x%04x\n", ethernetType);
    }
}

void EthernetTx(MemBuffer *buffer, MacAddress destMac, uint16_t ethernetType)
{
    MemBufferAddOffsetToPayload(buffer, -sizeof(EthernetHeader));
    EthernetHeader *header = (EthernetHeader*)(buffer->payload);
    memcpy(&header->destMac, &destMac, sizeof(header->destMac));
    memcpy(&header->srcMac, &myMac, sizeof(header->srcMac));
    header->ethernetType = htons(ethernetType);
    TapWrite(buffer->payload, buffer->size);
}
