#include <stdio.h>
#include <winsock2.h>
#include <windows.h>
#include <time.h>

#pragma comment(lib,"ws2_32.lib")

typedef struct {
    int seq,ack,isAck;
} Packet;

int main(){

    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2),&wsa);
    srand(time(NULL));

    int lossProb;
    printf("Packet loss %%: ");
    scanf("%d",&lossProb);

    SOCKET sfd,rfd,ssock;
    struct sockaddr_in saddr,raddr;

    sfd=socket(AF_INET,SOCK_STREAM,0);
    rfd=socket(AF_INET,SOCK_STREAM,0);

    saddr.sin_family=AF_INET;
    saddr.sin_port=htons(9000);
    saddr.sin_addr.s_addr=INADDR_ANY;

    bind(sfd,(struct sockaddr*)&saddr,sizeof(saddr));
    listen(sfd,1);

    printf("Router waiting sender...\n");
    ssock=accept(sfd,NULL,NULL);

    raddr.sin_family=AF_INET;
    raddr.sin_port=htons(9001);
    raddr.sin_addr.s_addr=inet_addr("127.0.0.1");

    connect(rfd,(struct sockaddr*)&raddr,sizeof(raddr));

    Packet pkt;

    while(1){

        recv(ssock,(char*)&pkt,sizeof(pkt),0);

        if(rand()%100<lossProb && !pkt.isAck){
            printf("Frame %d LOST\n",pkt.seq);
            continue;
        }

        int delay=rand()%2000;
        Sleep(delay);

        printf("Forward frame %d (delay=%d ms)\n",pkt.seq,delay);

        send(rfd,(char*)&pkt,sizeof(pkt),0);

        recv(rfd,(char*)&pkt,sizeof(pkt),0);
        send(ssock,(char*)&pkt,sizeof(pkt),0);
    }
}