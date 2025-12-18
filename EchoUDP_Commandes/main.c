#include <stdio.h>
#include <string.h>
#include <winsock2.h>
#include <time.h>

#define RCVBUFSIZE 32

int main() {
    WSADATA wsaData;
    SOCKET sock;
    struct sockaddr_in servAddr, cliAddr;
    int cliAddrLen;
    char buffer[RCVBUFSIZE];
    char response[RCVBUFSIZE];
    int recvMsgSize;
    int iResult;
    unsigned short servPort = 7;

    iResult = WSAStartup(MAKEWORD(2,2), &wsaData);
    if (iResult != 0) {
        return 1;
    }

    // socket UDP
    sock = socket(PF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (sock == INVALID_SOCKET) {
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
            printf("erreur recvfrom.\n");
            continue;
        }

        buffer[recvMsgSize] = '\0'; 
        printf("Message recu de %s : %s\n", inet_ntoa(cliAddr.sin_addr), buffer);

        if (strcmp(buffer, "PING") == 0) {
            strcpy(response, "PONG");
        } else if (strcmp(buffer, "TIME") == 0) {
            // l'heure actuelle
            time_t currentTime = time(NULL);
            struct tm* localTime = localtime(&currentTime);
            strftime(response, sizeof(response), "%H:%M:%S", localTime);
        } else if (strcmp(buffer, "HELLO") == 0) {
            strcpy(response, "Hi, client!");
        } else if (strcmp(buffer, "DATE") == 0) {
            time_t currentTime = time(NULL);
            struct tm* localTime = localtime(&currentTime);
            strftime(response, sizeof(response), "%d/%m/%Y", localTime);
        } else if (strcmp(buffer, "BYE") == 0) {
            strcpy(response, "Goodbye, client!");
        } else {
            strcpy(response, "Commande inconnue.");
        }

        // Envoyer 
        if (sendto(sock, response, strlen(response), 0, (struct sockaddr*)&cliAddr, cliAddrLen) != strlen(response)) {
            printf("Erreur sendto.\n");
        } else {
            printf("RReponse envoyee : %s\n", response);
        }
    }
    closesocket(sock);
    WSACleanup();
    return 0;
}


/*
int my_strlen(const char *str) {
    int length = 0;
    while (str[length] != '\0') {
        length++;
    }
    return length;
}
void my_strcpy(char *dest, const char *src) {
    while (*src != '\0') {
        *dest = *src;
        dest++;
        src++;
    }
    *dest = '\0';
}
int my_strcmp(const char *str1, const char *str2) {
    while (*str1 != '\0' && *str2 != '\0') {
        if (*str1 != *str2) {
            return (*str1 - *str2);
        }
        str1++;
        str2++;
    }
    return (*str1 - *str2);
}
*/
