#include <main.h>
#include <sys/socket.h>

// Helper function to convert a sockaddr structure
// to a human-readable IP or MAC address string
char *convert_sockaddr(struct sockaddr *addr) {
  static char buffer[BUFFER_SIZE];
  void *ip_addr;

  if (addr->sa_family == AF_INET) {
    ip_addr = &((struct sockaddr_in *)addr)->sin_addr;
  } else if (addr->sa_family == AF_INET6) {
    ip_addr = &((struct sockaddr_in6 *)addr)->sin6_addr;
  } else if (addr->sa_family == AF_LINK) {
    // Handle link-layer addresses (e.g., MAC addresses)
    struct sockaddr_dl *sdl = (struct sockaddr_dl *)addr;
    unsigned char *mac = (unsigned char *)LLADDR(sdl);
    snprintf(buffer, sizeof(buffer), "%02x:%02x:%02x:%02x:%02x:%02x", mac[0],
             mac[1], mac[2], mac[3], mac[4], mac[5]);
    return buffer;
  } else {
    snprintf(buffer, sizeof(buffer), "Unknown AF: %d", addr->sa_family);
    return buffer;
  }

  inet_ntop(addr->sa_family, ip_addr, buffer, sizeof(buffer));
  return buffer;
}
