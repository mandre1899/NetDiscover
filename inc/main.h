#pragma once

#define BUFFER_SIZE 1024

#include <stdio.h>
#include <unistd.h>

// Network Specific
#include <arpa/inet.h>
#include <ifaddrs.h>
#include <net/if_dl.h>
#include <sys/socket.h>
#include <sys/types.h>

void scan(void);
char *convert_sockaddr(struct sockaddr *addr);
