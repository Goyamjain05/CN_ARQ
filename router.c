#include <stdio.h>
#include <winsock2.h>
#include <windows.h>
#include <time.h>

#pragma comment(lib, "ws2_32.lib")

#define LOSS_PROB 20

typedef struct {
    int seq;
    int ack;
    int isAck;
} Packet;

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    srand(time(NULL));

    SOCKET senderSock, receiverSock;
    SOCKET sfd, rfd;

    struct sockaddr_in senderAddr, receiverAddr;

    sfd = socket(AF_INET, SOCK_STREAM, 0);
    rfd = socket(AF_INET, SOCK_STREAM, 0);

    senderAddr.sin_family = AF_INET;
    senderAddr.sin_port = htons(9000);
    senderAddr.sin_addr.s_addr = INADDR_ANY;

    bind(sfd, (struct sockaddr*)&senderAddr, sizeof(senderAddr));
    listen(sfd, 1);

    printf("ROUTER: Waiting for sender...\n");
    senderSock = accept(sfd, NULL, NULL);

    receiverAddr.sin_family = AF_INET;
    receiverAddr.sin_port = htons(9001);
    receiverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(rfd, (struct sockaddr*)&receiverAddr, sizeof(receiverAddr));

    Packet pkt;

    while(1) {
        recv(senderSock, (char*)&pkt, sizeof(pkt), 0);

        int anomaly = 0;

        if(rand()%100 < LOSS_PROB && !pkt.isAck) {
            printf("ROUTER: Packet %d LOST (bit=1)\n", pkt.seq);
            continue;
        }

        int delay = rand()%2000;
        Sleep(delay);

        if(delay > 1000) anomaly = 1;

        printf("ROUTER: Forward seq=%d bit=%d\n",
               pkt.seq, anomaly);

        send(rfd, (char*)&pkt, sizeof(pkt), 0);

        recv(rfd, (char*)&pkt, sizeof(pkt), 0);
        send(senderSock, (char*)&pkt, sizeof(pkt), 0);
    }

    WSACleanup();
}
