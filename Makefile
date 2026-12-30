# File:    Makefile
# Author:  Md Shahed
# Created: 2026-12-30
# Project: Reliable UDP File Transfer
#
# Usage:
#   make         build the server
#   make clean   delete the built program

# Warnings, debug info, and memory error checks
CFLAGS = -Wall -Wextra -g -fsanitize=address,undefined

all: rudp_server

# Build the server from its source file
rudp_server: src/server.c
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -f rudp_server

.PHONY: all clean
