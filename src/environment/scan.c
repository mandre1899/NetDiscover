#include <main.h>

void scan(void) {
  struct ifaddrs *ifap;

  getifaddrs(&ifap);
  for (struct ifaddrs *it = ifap; it != NULL; it = it->ifa_next) {
    printf("%s -> %s\n", convert_ip(it->ifa_addr), it->ifa_name);
  }
}
