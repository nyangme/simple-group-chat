#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>

int createTCPIPv4Socket();

struct sockaddr_in *createIPv4Address(char *ip, int port);

int createTCPIPv4Socket()
{
    return socket(AF_INET, SOCK_STREAM, 0); // address family is IPv4, socket type is TCP, protocol is default for address family and socket type
}

struct sockaddr_in *createIPv4Address(char *ip, int port)
{
    struct sockaddr_in *address = malloc(sizeof(struct sockaddr_in));
    address->sin_family = AF_INET; // address family is IPv4
    // 0-1023 is well known ports, 1024-49151 is reserved and 49152-65535 is the ephemeral port numbers.
    address->sin_port = htons(port); // address.sin_port is the port number, htons converts the port number from host byte order to network byte order
    if (strlen(ip) == 0)
        address->sin_addr.s_addr = INADDR_ANY; // if ip is empty string, bind to all available interfaces
    else
        inet_pton(AF_INET, ip, &address->sin_addr.s_addr); // convert the ip address from string to binary and store it in address.sin_addr
    return address;
}