# NetDiscover

This is a full self-coded practice project to first send ARP/ICMP in a network afterwards the scanner tests for common services HTTP(S)/SSH/FTP.

## First Step

We begin with going through all network interfaces(`getifaddrs`). Iterating through the linked list of the available interfaces on the host is crutial to
find the network the host is in. Mostly we will need the network on en0 or eth0, since these are the most common interfaces and they are also
not only virtual interfaces(they operate with a NIC).
