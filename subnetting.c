
#include <stdio.h>
#include <math.h>

int main()
{
    int a, b, c, d, prefix;
    unsigned int ip, mask, network, broadcast;
    unsigned int total, hosts;

    printf("Enter IP Address: ");
    scanf("%d.%d.%d.%d", &a, &b, &c, &d);

    printf("Enter CIDR Prefix (0-32): ");
    scanf("%d", &prefix);

    // Validate IP address
    if(a < 0 || a > 255 ||
       b < 0 || b > 255 ||
       c < 0 || c > 255 ||
       d < 0 || d > 255 ||
       prefix < 0 || prefix > 32)
    {
        printf("Invalid IP Address or Prefix!\n");
        return 0;
    }

    // Convert IP into 32-bit number
    ip = ((unsigned int)a << 24) |
         ((unsigned int)b << 16) |
         ((unsigned int)c << 8) |
         (unsigned int)d;

    // Calculate subnet mask
    if(prefix == 0)
        mask = 0;
    else
        mask = 0xFFFFFFFFu << (32 - prefix);

    // Calculate network address
    network = ip & mask;

    // Calculate broadcast address
    broadcast = network | (~mask);

    // Calculate total addresses and hosts
    total = 1ULL << (32 - prefix);

    if(prefix <= 30)
        hosts = total - 2;
    else
        hosts = total;

    // Display subnet mask
    printf("\nSubnet Mask: %u.%u.%u.%u\n",
           (mask >> 24) & 255,
           (mask >> 16) & 255,
           (mask >> 8) & 255,
           mask & 255);

    // Display network address
    printf("Network Address: %u.%u.%u.%u\n",
           (network >> 24) & 255,
           (network >> 16) & 255,
           (network >> 8) & 255,
           network & 255);

    // Display broadcast address
    printf("Broadcast Address: %u.%u.%u.%u\n",
           (broadcast >> 24) & 255,
           (broadcast >> 16) & 255,
           (broadcast >> 8) & 255,
           broadcast & 255);

    printf("Total Addresses: %u\n", total);
    printf("Usable Hosts: %u\n", hosts);

    return 0;
}
