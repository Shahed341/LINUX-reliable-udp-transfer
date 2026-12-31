/*
 * File:    checksum.c
 * Author:  Md Shahed
 * Created: 2026-12-30
 * Project: Reliable UDP File Transfer
 *
 * TODO: CRC-32 used to detect damaged messages
 */

#include "packet.h"

uint32_t rudp_crc32(const uint8_t *buf, size_t n)
{
    uint32_t crc = 0xffffffffu;
    for (size_t i = 0; i < n; i++) {
        crc ^= buf[i];
        for (int bit = 0; bit < 8; bit++)
            crc = (crc >> 1) ^ (0xedb88320u & (0u - (crc & 1u)));
    }
    return ~crc;
}

