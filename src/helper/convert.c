#include <main.h>

char *convert_ip(struct sockaddr *addr) {
  static char buffer[BUFFER_SIZE];
  void *ip_addr;

  if (addr->sa_family == AF_INET) {
    ip_addr = &((struct sockaddr_in *)addr)->sin_addr;
  } else if (addr->sa_family == AF_INET6) {
    ip_addr = &((struct sockaddr_in6 *)addr)->sin6_addr;
  } else {
    return NULL; // Unsupported address family
  }

  inet_ntop(addr->sa_family, ip_addr, buffer, sizeof(buffer));
  return buffer;
}
