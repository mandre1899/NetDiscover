#include <main.h>
#include <sys/socket.h>

// Helper function to convert a sockaddr structure
// to a human-readable IP or MAC address string
const char *convert_sockaddr(const struct sockaddr *sa, char *buf,
                             size_t buflen) {
  if (!sa)
    return NULL;
  switch (sa->sa_family) {
  case AF_INET:
    return inet_ntop(AF_INET, &((const struct sockaddr_in *)sa)->sin_addr, buf,
                     buflen);
  case AF_INET6:
    return inet_ntop(AF_INET6, &((const struct sockaddr_in6 *)sa)->sin6_addr,
                     buf, buflen);
  default:
    return NULL;
  }
}
