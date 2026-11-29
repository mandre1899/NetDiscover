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
    if (it->interface == EN) {
      printf("Net-Interface: EN");
    } else if (it->interface == UTUN) {
      printf("Net-Interface: UTUN");
    } else if (it->interface == LLW) {
      printf("Net-Interface: UTUN");
    } else {
      printf("Network Interface not known");
    }
    printf("\n\n");
  }
  printf("\n\n");
}
