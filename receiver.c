#include <stdio.h>
#include <winsock2.h>
#include <windows.h>
#include <time.h>

#pragma comment(lib, "ws2_32.lib")

#define MAX_SEQ 8

typedef struct {
    int seq;
    int ack;
    int isAck;
} Packet;

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    srand(time(NULL));

    SOCKET sock, conn;
    struct sockaddr_in addr;

    sock = socket(AF_INET, SOCK_STREAM, 0);

    addr.sin_family = AF_INET;
    addr.sin_port = htons(9001);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(sock, (struct sockaddr*)&addr, sizeof(addr));
    listen(sock, 1);

    printf("RECEIVER: Waiting for router...\n");
    conn = accept(sock, NULL, NULL);

    Packet pkt;
    int expected = 0;

    while(1) {
        recv(conn, (char*)&pkt, sizeof(pkt), 0);

        Sleep(rand()%2000);

        if(pkt.seq == expected) {
            printf("RECEIVER: Received %d OK\n", pkt.seq);
            pkt.ack = pkt.seq;
            expected = (expected + 1) % MAX_SEQ;
        }
        else {
            printf("RECEIVER: Discarded %d\n", pkt.seq);
            pkt.ack = (expected - 1 + MAX_SEQ) % MAX_SEQ;
        }

        pkt.isAck = 1;
        send(conn, (char*)&pkt, sizeof(pkt), 0);
    }

    WSACleanup();
}
