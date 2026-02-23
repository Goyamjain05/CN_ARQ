#include <stdio.h>
#include <winsock2.h>
#include <windows.h>

#pragma comment(lib,"ws2_32.lib")

#define TIMEOUT 3000

typedef struct {
    int seq, ack, isAck;
} Packet;

int main() {

    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2),&wsa);

    SOCKET sock;
    struct sockaddr_in router;
    Packet pkt;

    sock = socket(AF_INET,SOCK_STREAM,0);

    router.sin_family=AF_INET;
    router.sin_port=htons(9000);
    router.sin_addr.s_addr=inet_addr("127.0.0.1");

    connect(sock,(struct sockaddr*)&router,sizeof(router));

    int frames;
    printf("Enter number of frames: ");
    scanf("%d",&frames);

    for(int i=0;i<frames;i++) {

        pkt.seq=i;
        pkt.isAck=0;

        DWORD timer;

        while(1) {

            printf("Sending frame %d\n",i);
            send(sock,(char*)&pkt,sizeof(pkt),0);

            timer=GetTickCount();

            while(GetTickCount()-timer<TIMEOUT) {

                fd_set readfds;
                FD_ZERO(&readfds);
                FD_SET(sock,&readfds);

                struct timeval tv={1,0};

                if(select(0,&readfds,NULL,NULL,&tv)>0) {
                    recv(sock,(char*)&pkt,sizeof(pkt),0);

                    if(pkt.isAck && pkt.ack==i) {
                        printf("ACK %d received\n",i);
                        goto next_frame;
                    }
                }
            }

            printf("Timeout → Resending frame %d\n",i);
        }

        next_frame:;
    }

    closesocket(sock);
    WSACleanup();
}