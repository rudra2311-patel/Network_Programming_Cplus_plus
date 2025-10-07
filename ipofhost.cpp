
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <netinet/in.h>
int main(int argc, char *argv[])
{
    if (argc != 2) {
        fprintf(stderr,"Usage: %s hostname\n", argv[0]);
        return 1;
    }
    struct addrinfo hints, *res, *p;
    int status;
    char ipstr[INET6_ADDRSTRLEN]; // big enough for IPv4 or IPv6
    // Step 1: fill out hints
    memset(&hints, 0, sizeof hints);
    hints.ai_family = AF_UNSPEC;    // Either IPv4 or IPv6
    hints.ai_socktype = SOCK_STREAM; // TCP stream sockets
    // Step 2: get address info
    if ((status = getaddrinfo(argv[1], NULL, &hints, &res)) != 0) {
        fprintf(stderr, "getaddrinfo error: %s\n", gai_strerror(status));
        return 2;
    }
    printf("IP addresses for %s:\n\n", argv[1]);
    // Step 3: loop through all results
    for(p = res; p != NULL; p = p->ai_next) {
        void *addr;
        const char *ipver;
        // get pointer to address (different for IPv4 and IPv6)
        if (p->ai_family == AF_INET) { // IPv4
            struct sockaddr_in *ipv4 = (struct sockaddr_in *)p->ai_addr;
            addr = &(ipv4->sin_addr);
            ipver = "IPv4";
        } else { // IPv6
            struct sockaddr_in6 *ipv6 = (struct sockaddr_in6 *)p->ai_addr;
            addr = &(ipv6->sin6_addr);
            ipver = "IPv6";
        }
        // convert the IP to a string and print it
        inet_ntop(p->ai_family, addr, ipstr, sizeof ipstr);
        printf("  %s: %s\n", ipver, ipstr);
    }

    // Step 4: free the linked list
    freeaddrinfo(res);

    return 0;
}
//- // i want to  link this file to my github how to setup
//- git init
//- git add .           