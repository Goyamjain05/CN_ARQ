#include <stdio.h>
#include <winsock2.h>
#include <windows.h>

#pragma comment(lib,"ws2_32.lib")

#define WINDOW 4
#define TIMEOUT 3000
#define MAX 50

typedef struct {
    int seq;
    int ack;
    int isAck;
} Packet;

DWORD timer[MAX];
int acked[MAX]={0};

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET sock;
    struct sockaddr_in router;
    Packet pkt;

    sock=socket(AF_INET,SOCK_STREAM,0);

    router.sin_family=AF_INET;
    router.sin_port=htons(9000);
    router.sin_addr.s_addr=inet_addr("127.0.0.1");

    connect(sock,(struct sockaddr*)&router,sizeof(router));

    int total;
    printf("Frames to send: ");
    scanf("%d",&total);

    int base=0,next=0;

    while(base<total){

        while(next<base+WINDOW && next<total){
            pkt.seq=next;
            pkt.isAck=0;

            send(sock,(char*)&pkt,sizeof(pkt),0);
            printf("Sent frame %d\n",next);

            timer[next]=GetTickCount();
            next++;
        }

        // receive ACK
        fd_set readfds;
        FD_ZERO(&readfds);
        FD_SET(sock,&readfds);

        struct timeval tv={1,0};

        if(select(0,&readfds,NULL,NULL,&tv)>0){
            recv(sock,(char*)&pkt,sizeof(pkt),0);

            if(pkt.isAck){
                printf("ACK %d received\n",pkt.ack);
                acked[pkt.ack]=1;
            }
        }

        // timeout check
        for(int i=base;i<next;i++){
            if(!acked[i] && GetTickCount()-timer[i]>TIMEOUT){
                printf("Timeout → Retransmitting %d\n",i);

                pkt.seq=i;
                pkt.isAck=0;
                send(sock,(char*)&pkt,sizeof(pkt),0);

                timer[i]=GetTickCount();
            }
        }

        while(acked[base] && base<total)
            base++;
    }

    closesocket(sock);
    WSACleanup();
}