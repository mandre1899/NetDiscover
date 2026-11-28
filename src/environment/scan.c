#include <main.h>

void scan(void) {
  struct ifaddrs *ifap;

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
      printf("Interface: %s, Address: %s\n", it->ifa_name, addr_str);
      printf("Interface: %s, Netmask: %s\n\n", it->ifa_name, sub_netmask);
    } else {
      printf("Interface: %s, Address: Unknown AF: %d\n", it->ifa_name,
             it->ifa_addr->sa_family);
    }
  }
}
