/*
 * File:    packet.h
 * Author:  Md Shahed
 * Created: 2026-12-30
 * Project: Reliable UDP File Transfer
 *
 * TODO: The RUDP packet: constants, struct and function declarations.
 * The full specification is in doc/Protocol.md
 */

#ifndef RUDP_PACKET_H
#define RUDP_PACKET_H


#include <stddef.h>
#include <stdint.h>
#include <sys/types.h>


#define RUDP_MAGIC 0x5255u /* "RU" */
#define RUDP_VERSION 1u
#define RUDP_HEADER_LEN 24u
#define RUDP_MAX_PAYLOAD 1200u
#define RUDP_MAX_PACKET (RUDP_HEADER_LEN + RUDP_MAX_PAYLOAD)
#define RUDP_WINDOW 64u /* most blocks in flight at once */


enum rudp_type {
    RUDP_SYM = 1,
    RUDP_SYNACK = 2,
    RUDP_DATA = 3,
    RUDP_ACK = 4,
    RUDP_FIN = 5,
    RUDP_FINACK = 6,
    RUDP_ERR = 7
};


/*
 * A decoded packet, in host byte order. This is not the wire layout
 * */
struct rudp_packet {
    uint8_t type;
    uint32_t conn_id;
    uint32_t seq;
    uint32_t ack;
    uint16_t window;
    uint16_t len; /* payload bytes in use */
    uint8_t payload[RUDP_MAX_PAYLOAD];
}

/* Write p to buf in wire format, checksum included.
 * Returns the number of bytes written, or -1 if p->len is over
 * RUDP_MAX_PAYLOAD or buf is too small. */
ssize_t rudp_encode(const struct rudp_packet *p, uint8_t *buf, size_t cap);

/* Parse n received bytes into out. Returns 0, or -1 if the bytes are not a
 * valid packet. buf comes from the network, so trust nothing in it. */
int rudp_decode(const uint8_t *buf, size_t n, struct rudp_packet *out);

/* CRC-32 as used by zlib and Ethernet. See checksum.c. */
uint32_t rudp_crc32(const uint8_t *buf, size_t n);
