#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <string.h>
#include <arpa/inet.h>
#include <iostream>
#include <signal.h>

using namespace std;

#define BUFLEN 255

void BuffWork(int sockClient);

int main(int argc, char const *argv[])
{
     signal(SIGCHLD, SIG_IGN);
     pid_t parent, child;
     parent = getpid();
     printf("Pid:");
     cout << parent <<"\n";
     struct sockaddr_in addr;
     socklen_t addr_len = sizeof(struct sockaddr_in);
     
     int sockMain,sockClient;
     if ((sockMain = socket(AF_INET,SOCK_STREAM,0)) < 0)
     {
          perror("Сервер не в состоянии открыть сокет.");
          exit(1);
     }
	
     
     bzero((char *)&addr, sizeof(addr));
     addr.sin_family = AF_INET;
     addr.sin_addr.s_addr = inet_addr("127.0.0.1");
     //addr.sin_port = 0;

     if (bind(sockMain,(const struct sockaddr *)&addr,sizeof(addr)))
     {
          perror("Связывание сервера прошло неудачно.");
          exit(1);
     }
     
     if(getsockname(sockMain, (struct sockaddr *)&addr, &addr_len ))
     {
          perror("Связывание сервера прошло неудачно.");
          exit(1);
     }

     printf("Сервер:\n");
     printf("\tIP адрес: %s\n", inet_ntoa(addr.sin_addr));
     printf("\tПорт: %d\n\n", ntohs(addr.sin_port));

     listen(sockMain, 5);
     for(;;)
     {
	    if((sockClient = accept(sockMain, 0, 0)) < 0)
         {
               perror("Неверный сокет для клиента");
               exit(1);
         }
	    child = fork();
	    if(child == 0)
         {
		   BuffWork(sockClient);
		   break;
	    }
     }
     close(sockClient);
     close(sockMain);
     return 0;
}

void BuffWork(int sockClient)
{
     char buf[BUFLEN];
     memset(buf,0,BUFLEN);
     for(;;)
     {
         int msgLength;
         if((msgLength= recv(sockClient, buf, BUFLEN, 0))<0)
         {
             perror("Неудалось получить сообщение."); 
             exit(1);
         }
         if(!strcmp(buf, "end") || msgLength == 0) break;
         printf("Pid процесса-потомка:%d\n", getpid());
         printf("Клиент:\n");
         printf("Сокет клиента: %d\n", sockClient);
         printf("Сообщение: %s\n\n", buf);
     }
     close(sockClient);
     //kill(getpid(), SIGTERM);
}