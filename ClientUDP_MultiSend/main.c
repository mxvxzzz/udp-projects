#include <stdio.h>
#include <string.h>
#include <winsock2.h>

#define RCVBUFSIZE 32

int main() {
    WSADATA wsaData;
    SOCKET sock;
    struct sockaddr_in servAddr;
    int servAddrLen;
    char message[RCVBUFSIZE];
    char buffer[RCVBUFSIZE];
    int msgLen, recvMsgSize;
    int iResult;
    unsigned short servPort = 7; 
    const char *servIP = "127.0.0.1"; // localhost

    
    iResult = WSAStartup(MAKEWORD(2,2), &wsaData);
    if (iResult != 0) {
        return 1;
    }
    sock = socket(PF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (sock == INVALID_SOCKET) {
        WSACleanup();
        return 1;
    }
    memset(&servAddr, 0, sizeof(servAddr));
    servAddr.sin_family = AF_INET;
    servAddr.sin_addr.s_addr = inet_addr(servIP);
    servAddr.sin_port = htons(servPort);

    while (1) {
        printf("Entrez un message a envoyer (ou 'exit' pour quitter) : ");
        fgets(message, RCVBUFSIZE, stdin);
        size_t len = strlen(message);
        if (len > 0 && message[len-1] == '\n') {
            message[len-1] = '\0';
        }
        if (strcmp(message, "exit") == 0) {
            break;
        }
        msgLen = strlen(message);
        if (sendto(sock, message, msgLen, 0, (struct sockaddr*)&servAddr, sizeof(servAddr)) != msgLen) {
            printf("erreur sendto.\n");
        }

        servAddrLen = sizeof(servAddr);
        recvMsgSize = recvfrom(sock, buffer, RCVBUFSIZE, 0, (struct sockaddr*)&servAddr, &servAddrLen);
        if (recvMsgSize < 0) {
        } else {
            buffer[recvMsgSize] = '\0';
        }
    }
    closesocket(sock);
    WSACleanup();
    return 0;
}