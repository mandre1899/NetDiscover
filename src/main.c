#include "scan.h"
#include <_stdio.h>
#include <main.h>
#include <stdio.h>

#define BUFFER_SIZE 1024

int main(void) {
  char buf_1[BUFFER_SIZE];
  char buf_2[BUFFER_SIZE];

  printf("Starting!");
  NetworkInfo *head = scan(); // Scan for available interfaces on the host
  if (!head)
    return 1;
  printf("Avaliable Networks for scanning...\n");
  for (NetworkInfo *it = head; it != NULL; it = it->next) {
    printf("IP-Address: %s\n",
           convert_sockaddr(it->ipAddress, buf_1, BUFFER_SIZE));
    printf("Subnet-Mask: %s\n",
           convert_sockaddr(it->subnetMask, buf_2, BUFFER_SIZE));
    printInterfaceType(&it->interface);
    printf("Iface-Plain: %s", it->interfaceName);
    printf("\n\n");
  }
  printf("\n\n");
}
