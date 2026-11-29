#pragma once

typedef enum e_interface { EN, UTUN, LLW } NetworkInterface;

typedef struct s_network_info {
  NetworkInterface interface; // General Network Interface Classification
  struct sockaddr *ipAddress;
  struct sockaddr *subnetMask;
  struct s_network_info *next;
} NetworkInfo;

NetworkInfo *scan(void);
