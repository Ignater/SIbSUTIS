#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <string.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <iostream>
#include <netdb.h>

using namespace std;
typedef struct sockaddr* saddrp;
//struct hostent *gethostbyname(const char *name);
#define BUFLEN 1001

int main(int argc, char const *argv[])
{
     struct hostent *hp;
     int sockfd;
     if ((sockfd = socket(AF_INET,SOCK_STREAM,0)) < 0)
     {
          perror("Клиент не в состоянии открыть сокет.");
          exit(1);
     };

     struct sockaddr_in addr = {};
     struct sockaddr_in servAddr = {};
     servAddr.sin_family = AF_INET;
     hp = gethostbyname(argv[1]);
     bcopy(hp->h_addr, &servAddr.sin_addr, hp->h_length);
     servAddr.sin_port = htons(atoi(argv[2]));
     bzero( (char *) &addr, sizeof(addr) ) ;
     addr.sin_family = AF_INET;
     addr.sin_addr.s_addr = htonl(INADDR_ANY);
     //addr.sin_port = htons(0);

     if(bind(sockfd,(const struct sockaddr *)&addr, sizeof(addr)))
     {
          perror("Связывание клиента прошло неудачно.");
          exit(1);
     }

     socklen_t addr_len = sizeof(struct sockaddr_in);
     if(connect(sockfd, (const struct sockaddr *)&servAddr,sizeof(servAddr)))
     {
          perror("Клиент не может соединиться с сервером.");
          exit(1);
     }

     char * buff = new char[BUFLEN];
     char tmp = argv[3][0];
     if(argc > 5)
     {
        if(atoi(argv[5]) == 1)
        {
            for(int i=0; i<BUFLEN; i++) 
            {
                buff[i] = tmp;
            }
            buff[BUFLEN] = '\0';
        }
     }
     else
     {
        buff[0] = tmp;
        buff[1] = '\0';
     }

     int flag = 1;
     for(;;)
     {
        if(send (sockfd,buff,strlen(buff),0) < 0)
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
     close(sockfd);
     return 0;
}