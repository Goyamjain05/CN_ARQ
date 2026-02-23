#include <stdio.h>
#include <winsock2.h>
#include <windows.h>
#include <time.h>

#pragma comment(lib,"ws2_32.lib")

typedef struct{
    int seq,ack,isAck;
} Packet;

int main(){

    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2),&wsa);
    srand(time(NULL));

    SOCKET sock,conn;
    struct sockaddr_in addr;

    sock=socket(AF_INET,SOCK_STREAM,0);

    addr.sin_family=AF_INET;
    addr.sin_port=htons(9001);
    addr.sin_addr.s_addr=INADDR_ANY;

    bind(sock,(struct sockaddr*)&addr,sizeof(addr));
    listen(sock,1);

    printf("Receiver waiting...\n");
    conn=accept(sock,NULL,NULL);

    Packet pkt;

    while(1){

        recv(conn,(char*)&pkt,sizeof(pkt),0);

        printf("Received frame %d\n",pkt.seq);

        int delay=rand()%2000;
        Sleep(delay);

        printf("Sending ACK %d (delay=%d ms)\n",pkt.seq,delay);

        pkt.ack=pkt.seq;
        pkt.isAck=1;

        send(conn,(char*)&pkt,sizeof(pkt),0);
    }
}