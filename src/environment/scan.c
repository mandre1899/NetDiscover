#include "scan.h"
#include <main.h>
#include <string.h>
#include <sys/socket.h>

NetworkInfo *scan(void) {
  struct ifaddrs *ifap;
  NetworkInfo *head = NULL;
  NetworkInfo *Next = NULL;

  char buffer[BUFFER_SIZE];
  char netmask_buffer[BUFFER_SIZE];
  getifaddrs(&ifap);
  for (struct ifaddrs *it = ifap; it != NULL; it = it->ifa_next) {
    if (it->ifa_addr == NULL)
      continue;

    const char *addr_str =
        convert_sockaddr(it->ifa_addr, buffer, sizeof(buffer));
    const char *sub_netmask = convert_sockaddr(it->ifa_netmask, netmask_buffer,
                                               sizeof(netmask_buffer));
    if (addr_str != NULL) {
      NetworkInfo *info = malloc(sizeof(NetworkInfo));
      if (head != NULL) {
        Next->next = info;
        Next = info;
      } else {
        head = info;
        Next = info;
      }
      info->ipAddress = malloc(sizeof(struct sockaddr));
      info->subnetMask = malloc(sizeof(struct sockaddr));
      printf("Interface: %s\n", it->ifa_name);
      if (!strncmp(it->ifa_name, "en", 2)) {
        info->interface = EN;
      } else if (!strncmp(it->ifa_name, "utun", 4)) {
        info->interface = UTUN;
      } else if (!strncmp(it->ifa_name, "llw", 3)) {
        info->interface = LLW;
      }
      info->ipAddress = it->ifa_addr;
      info->subnetMask = it->ifa_netmask;
    }
  }
  printf("\n-----------------------\n");
  return head;
}
