#include <stdio.h>
#include <winsock2.h>
#include <windows.h>
#include <time.h>

#pragma comment(lib, "ws2_32.lib")

#define WINDOW 4
#define MAX_SEQ 8
#define TIMEOUT 3000

typedef struct {
    int seq;
    int ack;
    int isAck;
} Packet;

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET sock;
    struct sockaddr_in router;
    Packet pkt;

    sock = socket(AF_INET, SOCK_STREAM, 0);

    router.sin_family = AF_INET;
    router.sin_port = htons(9000);
    router.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(sock, (struct sockaddr*)&router, sizeof(router));

    int base = 0, nextseq = 0;
    DWORD timer = GetTickCount();

    while(base < 10) {

        while((nextseq - base + MAX_SEQ) % MAX_SEQ < WINDOW) {
            pkt.seq = nextseq;
            pkt.isAck = 0;

            printf("SENDER: Sending %d\n", pkt.seq);
            send(sock, (char*)&pkt, sizeof(pkt), 0);

            if(base == nextseq)
                timer = GetTickCount();

            nextseq = (nextseq + 1) % MAX_SEQ;
        }

        fd_set readfds;
        FD_ZERO(&readfds);
        FD_SET(sock, &readfds);

        struct timeval tv = {1,0};

        if(select(0, &readfds, NULL, NULL, &tv) > 0) {
            recv(sock, (char*)&pkt, sizeof(pkt), 0);

            if(pkt.isAck) {
                printf("SENDER: ACK %d received\n", pkt.ack);
                base = (pkt.ack + 1) % MAX_SEQ;
                timer = GetTickCount();
            }
        }

        if(GetTickCount() - timer > TIMEOUT) {
            printf("SENDER: TIMEOUT → Retransmitting\n");

            for(int i = base; i != nextseq;
                i = (i + 1) % MAX_SEQ) {

                pkt.seq = i;
                pkt.isAck = 0;
                send(sock, (char*)&pkt, sizeof(pkt), 0);
            }

            timer = GetTickCount();
        }
    }

    closesocket(sock);
    WSACleanup();
}
