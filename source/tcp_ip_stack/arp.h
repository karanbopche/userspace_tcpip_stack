#pragma once

#include <stdint.h>
#include <string.h>
#include "ethernet.h"
#include "ipv4.h"
#include "mem_pool.h"

MacAddress GetMacAddressForIp(IpAddress ip);
void ArpRx(MemBuffer *buffer);
void ArpSendGratuitous();
