#pragma once

#include <stdint.h>

#define MSG_HELLO 1
#define MSG_ACK   2

struct Packet
{
    uint8_t type;
};