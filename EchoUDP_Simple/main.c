#include <stdio.h>
#include <winsock2.h>
#include <stdlib.h>    

#define RCVBUFSIZE 32

int main() {

    WSADATA wsaData;
    SOCKET sock;
    struct sockaddr_in servAddr, cliAddr;

    int cliAddrLen;
    char buffer[RCVBUFSIZE];
    int recvMsgSize;
    int iResult;
    unsigned short servPort = 7; 

    iResult = WSAStartup(MAKEWORD(2,2), &wsaData);
    if (iResult != 0) {
        printf("WSAStartup failed: %d\n", iResult);
        return 1;
    }

    sock = socket(PF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (sock == INVALID_SOCKET) {
        printf("Erreur creation socket : %d\n", WSAGetLastError());
        WSACleanup();
        return 1;
    }

    memset(&servAddr, 0, sizeof(servAddr));  

    servAddr.sin_family = AF_INET;
    servAddr.sin_addr.s_addr = htonl(INADDR_ANY);

    servAddr.sin_port = htons(servPort);

    iResult = bind(sock, (struct sockaddr*)&servAddr, sizeof(servAddr));
    if (iResult == SOCKET_ERROR) {
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    while (1) {
        cliAddrLen = sizeof(cliAddr);
        recvMsgSize = recvfrom(sock, buffer, RCVBUFSIZE, 0, (struct sockaddr*)&cliAddr, &cliAddrLen);
        if (recvMsgSize < 0) {
            printf("Erreur recvfrom.\n");
            continue;
        }

        buffer[recvMsgSize] = '\0'; 
        printf("message recu de %s : %s\n", inet_ntoa(cliAddr.sin_addr), buffer);
        if (sendto(sock, buffer, recvMsgSize, 0, (struct sockaddr*)&cliAddr, cliAddrLen) != recvMsgSize) {
            printf("Erreur sendto.\n");
        }
        else {
            printf("Message renvoye a %s : %s\n", inet_ntoa(cliAddr.sin_addr), buffer);
        }
    }
    closesocket(sock);
    WSACleanup();
    return 0;
}