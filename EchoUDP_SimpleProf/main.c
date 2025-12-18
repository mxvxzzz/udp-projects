#include <stdio.h>      /* for printf(), fprintf() */
#include <winsock.h>    /* for socket(), bind(), recvfrom(), sendto(), etc. */
#include <stdlib.h>     /* for exit() */

#define ECHOMAX 255     /* Longest string to echo */

int main() {
    int sock;
    struct sockaddr_in echoServAddr; /* Adresse locale */
    struct sockaddr_in echoClntAddr; /* Adresse client */
    char echoBuffer[ECHOMAX];        /* Buffer pour echo */
    unsigned short echoServPort = 7; /* Port 7 = echo */
    int cliLen;
    int recvMsgSize;
    WSADATA wsaData;

    // Activer Winsock
    if (WSAStartup(MAKEWORD(2,0), &wsaData) != 0) {
        fprintf(stderr, "WSAStartup() failed\n");
        exit(1);
    }

    // Créer socket UDP
    if ((sock = socket(PF_INET, SOCK_DGRAM, IPPROTO_UDP)) < 0) {
        fprintf(stderr, "socket() failed\n");
        exit(1);
    }
    memset(&echoServAddr, 0, sizeof(echoServAddr)); /* Nettoyer */
    echoServAddr.sin_family = AF_INET;
    echoServAddr.sin_addr.s_addr = htonl(INADDR_ANY);
    echoServAddr.sin_port = htons(echoServPort);

    if (bind(sock, (struct sockaddr *) &echoServAddr, sizeof(echoServAddr)) < 0) {
        fprintf(stderr,"bind() failed\n");
        exit(1);
    }
    while (1) {
        cliLen = sizeof(echoClntAddr);
        if ((recvMsgSize = recvfrom(sock, echoBuffer, ECHOMAX, 0,
                                    (struct sockaddr *) &echoClntAddr, &cliLen)) < 0) {
            fprintf(stderr, "recvfrom() failed\n");
            exit(1);
        }
        if (sendto(sock, echoBuffer, recvMsgSize, 0,
                   (struct sockaddr *) &echoClntAddr, cliLen) != recvMsgSize) {
            fprintf(stderr, "sendto() failed\n");
            exit(1);
        }
    }
    closesocket(sock);
    WSACleanup();

    return 0;
}
