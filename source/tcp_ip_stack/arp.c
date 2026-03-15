#include <stdio.h>
#include <arpa/inet.h>
#include "arp.h"
#include "ethernet.h"

typedef struct
{
    IpAddress ip;
    MacAddress mac;
} ArpCacheEntry;

typedef struct
{
    uint16_t hardwareType;
    uint16_t protocolType;
    uint8_t hardwareSize;
    uint8_t protocolSize;
    uint16_t opcode;
    MacAddress senderMac;
    IpAddress senderIp;
    MacAddress targetMac;
    IpAddress targetIp;
} __attribute__((packed)) ArpPacket;

static ArpCacheEntry arpCache[10];

static void ArpReply(MemBuffer *buffer, MacAddress targetMac, IpAddress targetIp)
{
    ArpPacket *reply = (ArpPacket *)buffer->payload;
    reply->hardwareType = htons(1);
    reply->protocolType = htons(0x0800);
    reply->hardwareSize = 6;
    reply->protocolSize = 4;
    reply->opcode = htons(2);
    reply->senderIp = GetMyIpAddress();
    reply->senderMac = GetMyMacAddress();
    reply->targetIp = targetIp;
    reply->targetMac = targetMac;
    printf("Sending ARP reply: %u.%u.%u.%u is at %02x:%02x:%02x:%02x:%02x:%02x\n",
           reply->senderIp.b[0], reply->senderIp.b[1], reply->senderIp.b[2], reply->senderIp.b[3],
           reply->senderMac.b[0], reply->senderMac.b[1], reply->senderMac.b[2], reply->senderMac.b[3], reply->senderMac.b[4], reply->senderMac.b[5]);
    EthernetTx(buffer, targetMac, 0x0806);
}

static void UpdateArpCache(IpAddress ip, MacAddress mac)
{
    printf("Updating ARP cache: %u.%u.%u.%u is at %02x:%02x:%02x:%02x:%02x:%02x\n",
           ip.b[0], ip.b[1], ip.b[2], ip.b[3],
           mac.b[0], mac.b[1], mac.b[2], mac.b[3], mac.b[4], mac.b[5]);
    for (size_t i = 0; i < sizeof(arpCache) / sizeof(arpCache[0]); ++i)
    {
        if (memcmp(&arpCache[i].ip, &ip, sizeof(IpAddress)) == 0)
        {
            memcpy(&arpCache[i].mac, &mac, sizeof(MacAddress));
            return;
        }
    }
    IpAddress emptyIp = {0};
    for (size_t i = 0; i < sizeof(arpCache) / sizeof(arpCache[0]); ++i)
    {
        if (memcmp(&arpCache[i].ip, &emptyIp, sizeof(IpAddress)) == 0)
        {
            memcpy(&arpCache[i].ip, &ip, sizeof(IpAddress));
            memcpy(&arpCache[i].mac, &mac, sizeof(MacAddress));
            return;
        }
    }
}

MacAddress GetMacAddressForIp(IpAddress ip)
{
    MacAddress emptyMac = {0};
    for (size_t i = 0; i < sizeof(arpCache) / sizeof(arpCache[0]); ++i)
    {
        if (memcmp(&arpCache[i].ip, &ip, sizeof(IpAddress)) == 0)
        {
            memcpy(&emptyMac, &arpCache[i].mac, sizeof(MacAddress));
        }
    }
    return emptyMac;
}


void ArpRx(MemBuffer *buffer)
{
    ArpPacket *arpPacket = (ArpPacket *)buffer->payload;
    uint16_t opcode = ntohs(arpPacket->opcode);
    if (opcode == 1) // ARP Request
    {
        IpAddress const myIp = GetMyIpAddress();
        UpdateArpCache(arpPacket->senderIp, arpPacket->senderMac);
        if (memcmp(&arpPacket->targetIp, &myIp, sizeof(IpAddress)) == 0)
        {
            ArpReply(buffer, arpPacket->senderMac, arpPacket->senderIp);
        }
    }
    else if (opcode == 2) // ARP Reply
    {
        UpdateArpCache(arpPacket->senderIp, arpPacket->senderMac);
    }
}
