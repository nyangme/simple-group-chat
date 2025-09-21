#include "stdio.h"
#include <sys/socket.h>
#include <netinet/in.h>
#include "../socketUtils.c"
#include <unistd.h>
#include "pthread.h"

void listenAndPrint(int socketFD);

void startListeningAndPrintMessagesOnNewThread(int socketFD);

int main()
{
    int socketFD = createTCPIPv4Socket();

    struct sockaddr_in *address = createIPv4Address("127.0.0.1", 2000);

    int result = connect(socketFD, (struct sockaddr *)address, sizeof(*address));

    if (result == 0)
        printf("Connection was successful\n");
    else
    {
        printf("Connection failed\n");
        return 0;
    }

    char *name;
    size_t nameSize = 0;
    printf("Enter your name:\n");
    ssize_t nameCount = getline(&name, &nameSize, stdin);
    name[nameCount - 1] = 0;

    char *line;
    size_t lineSize = 0;
    printf("Type exit to quit\nEnter message:\n");

    startListeningAndPrintMessagesOnNewThread(socketFD);

    char buffer[1024];

    while (1)
    {
        ssize_t charCount = getline(&line, &lineSize, stdin);

        sprintf(buffer, "%s:%s", name, line);

        if (charCount > 0)
        {
            if (strcmp(line, "exit\n") == 0)
            {
                printf("Exiting...\n");
                break;
            }
            ssize_t amountSent = send(socketFD, buffer, strlen(buffer), 0);
        }
    }

    close(socketFD);

    return 0;
}

void listenAndPrint(int socketFD)
{
    char buffer[1024];
    while (1)
    {
        ssize_t amountReceived = recv(socketFD, buffer, 1024, 0);

        if (amountReceived > 0)
        {
            buffer[amountReceived] = 0;
            printf("Message received: %s", buffer);
        }
        if (amountReceived == 0)
        {
            printf("Client disconnected\n");
            break;
        }
    }
    close(socketFD);
}

void startListeningAndPrintMessagesOnNewThread(int socketFD)
{
    pthread_t id;
    pthread_create(&id, NULL, listenAndPrint, socketFD);
}