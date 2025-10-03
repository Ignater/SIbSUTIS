#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <string.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <iostream>
#include <netdb.h>

using namespace std;

int main(int argc, char const *argv[])
{
     struct hostent *hp;
     int sock;
     if ((sock = socket(AF_INET,SOCK_STREAM,0)) < 0)
     {
          perror("Клиент не в состоянии открыть сокет.");
          exit(1);
     }
     struct sockaddr_in addr = {};
     struct sockaddr_in servAddr = {};
     servAddr.sin_family = AF_INET;
     hp = gethostbyname(argv[1]);
     bcopy(hp->h_addr, &servAddr.sin_addr, hp->h_length);
     servAddr.sin_port = htons(atoi(argv[2]));
     bzero((char *) &addr, sizeof(addr));
     addr.sin_family = AF_INET;
     addr.sin_addr.s_addr = inet_addr("127.0.0.1");
     //addr.sin_port = 0;

     if(bind(sock,(const struct sockaddr *)&addr, sizeof(addr)))
     {
          perror("Связывание клиента прошло неудачно.");
          exit(1);
     }


     socklen_t addr_len = sizeof(struct sockaddr_in);
     if(connect(sock, (const struct sockaddr *)&servAddr,sizeof(servAddr)))
     {
          perror("Клиент не может соединиться с сервером.");
          exit(1);
     }
     int flag = 1;
     for(;;)
     {
	    if(send (sock,argv[3],strlen(argv[3]),0) < 0)
         {
               perror("Проблемы с пересылкой.\n");
               exit(1);
         }
         if(flag) 
          {
               printf("Перессылка началась.\n");
               flag = 0;
          }
	    sleep(atoi(argv[4]));
     }
     send (sock,"end",strlen("end"),0);
     close(sock);
     return 0;
}