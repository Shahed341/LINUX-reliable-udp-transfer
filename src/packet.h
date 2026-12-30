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
