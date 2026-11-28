#include <arpa/inet.h>
#include <netdb.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define BUFFER_SIZE 1024

int main(void) {
  char hostname[BUFFER_SIZE];
  ssize_t r = 0;
  int status = 0;
  struct addrinfo hints;
  struct addrinfo *res;

  memset(hostname, 0, sizeof(hostname));
  write(1, "Enter hostname: ", 16);
  r = read(0, hostname, BUFFER_SIZE);
  if (r <= 0) {
    fprintf(stderr, "Error reading hostname\n");
    return 1;
  }
  hostname[r - 1] = '\0'; // minus 1 because of the newline character from
                          // pressing enter in the terminal
  printf("Host: %s", hostname);

  memset(&hints, 0, sizeof(hints));
  hints.ai_family = AF_UNSPEC;     // Allow IPv4 or IPv6
  hints.ai_socktype = SOCK_STREAM; // TCP socket
  hints.ai_flags = AI_PASSIVE;     // For wildcard IP address

  status = getaddrinfo(hostname, NULL, &hints, &res);
  if (status != 0) {
    fprintf(stderr, "getaddrinfo: %s\n", gai_strerror(status));
    printf("%d", status);
    if (status == EAI_SYSTEM) {
      printf("System Error;");
    }
  }

  for (struct addrinfo *p = res; p != NULL; p = p->ai_next) {
    char ipstr[INET6_ADDRSTRLEN];
    void *addr;
    if (p->ai_family == AF_INET) {
      struct sockaddr_in *ipv4 = (struct sockaddr_in *)p->ai_addr;
      addr = &(ipv4->sin_addr);
    } else {
      struct sockaddr_in6 *ipv6 = (struct sockaddr_in6 *)p->ai_addr;
      addr = &(ipv6->sin6_addr);
    }
    printf("IP address: %s\n",
           inet_ntop(p->ai_family, addr, ipstr, sizeof(ipstr)));
  }
}
