#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h>
#include <inttypes.h> // uint16_t

#define ECHOMAX 255 

int main(int argc, char *argv[]) {
    int sock;
    struct sockaddr_in echoServAddr;
    struct sockaddr_in fromAddr;
    unsigned short echoServPort;
    char *servIP;
    char *echoString;
    char echoBuffer[ECHOMAX + 1];
    int echoStringLen;
    int fromSize;
    int respStringLen;
    WSADATA wsaData;

    if (argc != 4) {
        fprintf(stderr, "utilisation : %s <Server IP> <Echo Word> <Port>\n", argv[0]);
        exit(1);
    }

    servIP = argv[1];        
    echoString = argv[2];    
    echoServPort = atoi(argv[3]); 
    if (WSAStartup(MAKEWORD(2,0), &wsaData) != 0) {
        fprintf(stderr, "WSAStartup() failed\n");
        exit(1);
    }

    // cre socket UDP
    if ((sock = socket(PF_INET, SOCK_DGRAM, IPPROTO_UDP)) < 0) {
        fprintf(stderr, "socket() failed\n");
        exit(1);
    }

    memset(&echoServAddr, 0, sizeof(echoServAddr));
    echoServAddr.sin_family = AF_INET;
    echoServAddr.sin_addr.s_addr = inet_addr(servIP);
    echoServAddr.sin_port = htons(echoServPort);

    echoStringLen = strlen(echoString);

    if (sendto(sock, echoString, echoStringLen, 0, (struct sockaddr *)&echoServAddr, sizeof(echoServAddr)) != echoStringLen) {
        fprintf(stderr, "sendyo() number of bytes different than expected\n");
        exit(1);
    }

    fromSize = sizeof(fromAddr);
    if ((respStringLen = recvfrom(sock, echoBuffer, ECHOMAX, 0, (struct sockaddr *)&fromAddr, &fromSize)) != echoStringLen) {
        fprintf(stderr, "recvfrom() unexpected number of bytes\n");
        exit(1);
    }
    if (echoServAddr.sin_addr.s_addr != fromAddr.sin_addr.s_addr) {
        fprintf(stderr, "Erreur : reponse recu d'un autre serveur : %s\n", inet_ntoa(fromAddr.sin_addr));
        exit(1);
    }

    echoBuffer[respStringLen] = '\0';
    closesocket(sock);
    WSACleanup();
    return 0;
}
