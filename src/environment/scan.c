#include <main.h>

void scan(void) {
  struct ifaddrs *ifap;

  getifaddrs(&ifap);
  for (struct ifaddrs *it = ifap; it != NULL; it = it->ifa_next) {
    printf("%s\n", it->ifa_name);
  }
}
