#pragma once

#include <stdint.h>
#include <string.h>

#include "ipv4.h"
#include "mem_pool.h"


void IcmpRx(IpAddress sourceIp, MemBuffer *buffer);
