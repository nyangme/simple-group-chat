#include "stdio.h"
#include <sys/socket.h>
#include <netinet/in.h>
#include "../socketUtils.c"
#include <unistd.h>
#include "pthread.h"

struct acceptedSocket
{
    int acceptedSocketFD;
    struct sockaddr_in address;
    int error;
    int acceptedSuccessfully;
};

struct acceptedSocket *acceptIncomingConnection(int serverSocketFD);

void sendReceivedMessageToOtherClients(char *buffer, int socketFd);

void receiveAndPrintIncomingData(int socketFD);

void receiveAndPrintIncomingDataOnNewThread(int socketFD);

void startAcceptingIncomingConnection(int serverSocketFD);

struct acceptedSocket acceptedSockets[10];
int acceptedSocketsCount = 0;

int main()
{
    int serverSocketFD = createTCPIPv4Socket();

    struct sockaddr_in *serverAddress = createIPv4Address("", 2000);

    int result = bind(serverSocketFD, (struct sockaddr *)serverAddress, sizeof(*serverAddress));
    if (result == 0)
        printf("Server was bound successfully\n");

    int listenResult = listen(serverSocketFD, 10);

    startAcceptingIncomingConnection(serverSocketFD);

    shutdown(serverSocketFD, SHUT_RDWR);

    return 0;
}

struct acceptedSocket *acceptIncomingConnection(int serverSocketFD)
{
    struct sockaddr_in clientAddress;
    int clientAddressSize = sizeof(struct sockaddr_in);
    int clientSocketFD = accept(serverSocketFD, (struct sockaddr *)&clientAddress, &clientAddressSize);
    struct acceptedSocket *acceptedSocket = malloc(sizeof(struct acceptedSocket));
    acceptedSocket->acceptedSocketFD = clientSocketFD;
    acceptedSocket->address = clientAddress;
    acceptedSocket->acceptedSuccessfully = clientSocketFD > 0;
    if (!acceptedSocket->acceptedSuccessfully)
        acceptedSocket->error = clientSocketFD;
    return acceptedSocket;
}

void sendReceivedMessageToOtherClients(char *buffer, int socketFd)
{
    for (int i = 0; i < acceptedSocketsCount; i++)
    {
        if (acceptedSockets[i].acceptedSocketFD != socketFd)
        {
            send(acceptedSockets[i].acceptedSocketFD, buffer, strlen(buffer), 0);
        }
    }
}

void receiveAndPrintIncomingData(int socketFD)
{
    char buffer[1024];
    while (1)
    {
        ssize_t amountReceived = recv(socketFD, buffer, 1024, 0);

        if (amountReceived > 0)
        {
            buffer[amountReceived] = 0;
            printf("Message received-> %s", buffer);

            sendReceivedMessageToOtherClients(buffer, socketFD);
        }
        if (amountReceived == 0)
        {
            printf("Client disconnected\n");
            break;
        }
    }
    close(socketFD);
}

void receiveAndPrintIncomingDataOnNewThread(int socketFD)
{
    pthread_t id;
    pthread_create(&id, NULL, receiveAndPrintIncomingData, socketFD);
}

void startAcceptingIncomingConnection(int serverSocketFD)
{
    while (1)
    {
        struct acceptedSocket *clientSocket = acceptIncomingConnection(serverSocketFD);

        acceptedSockets[acceptedSocketsCount++] = *clientSocket;

        receiveAndPrintIncomingDataOnNewThread(clientSocket->acceptedSocketFD);
    }
}