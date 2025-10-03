#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <string.h>
#include <arpa/inet.h>
#include <iostream>
#include <signal.h>
#include <pthread.h>
#include <fstream>
#include <sys/time.h>
#define MAXLINE 256
using namespace std;
typedef struct sockaddr* saddrp;

#define BUFLEN 81


int main(int argc, char const *argv[])
{
		char buffer[MAXLINE];
		int i,sfd;
		int msock, nready;

		if ((msock = socket(AF_INET,SOCK_STREAM,0)) < 0)
    {
        perror("Сервер не в состоянии открыть сокет.");
        exit(1);
    }

  	int client[FD_SETSIZE], maxi = -1;

		socklen_t addr_len = sizeof(struct sockaddr_in);
		struct sockaddr_in addr = {};
		struct sockaddr_in src_addr ={};

   	bzero( (char *) &addr, sizeof( addr ) );
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    //addr.sin_port = htons(0);
 
  	if (bind(msock,(const struct sockaddr *)&addr,sizeof(addr)))
  	{
    		perror("Связывание сервера прошло неудачно.");
     		exit(1);
  	}
  
  	if(getsockname(msock, (struct sockaddr *)&addr, &addr_len ))
  	{
  	   perror("Связывание сервера прошло неудачно.");
  	   exit(1);
  	}      
 
  	printf("Сервер:\n");
  	printf("\tIP адрес: %s\n", inet_ntoa(addr.sin_addr));
    printf("\tПорт: %d\n\n", ntohs(addr.sin_port));

  	listen(msock, 5);
	fd_set rfds; 
	fd_set afds; 
	int fd, nfds, ssock;
	nfds = msock;
	FD_ZERO(&afds); 
	FD_ZERO(&rfds); 
	FD_SET(msock, &afds);
	for (i = 0; i < FD_SETSIZE; i++)
	{
		client[i] = -1;
	}
	for(;;) 
	{
		rfds = afds;
		nready = select(nfds+1, &rfds, NULL, NULL, NULL);
		if (FD_ISSET(msock, &rfds)) 
		{ 
			socklen_t len = sizeof(struct sockaddr_in);
			ssock = accept(msock, (saddrp)&src_addr, &len );
			for (i = 0; i < FD_SETSIZE; i++)
			{
				if (client[i] < 0) 
				{
    				client[i] = ssock;
					break;
				}
			}
			FD_SET(ssock, &afds);
 			if (ssock > nfds) nfds = ssock;   
			if (i > maxi) maxi = i; 
			if (--nready <= 0) continue;
		}
		for (i = 0; i <= maxi; i++) 
		{
			if ((sfd = client[i]) < 0) continue;
			if (FD_ISSET(sfd, &rfds)) 
			{
				bzero(buffer, sizeof(buffer));
				if ((read(sfd, buffer, MAXLINE)) == 0)
				{
					close(sfd);
					FD_CLR(sfd, &afds);
	    			client[i] = -1;
    			} 
    			else
    			{
    				printf("Клиент:\n");
    	   			printf("Сокет клиента: %d\n", sfd);
        			printf("Сообщение: %s\n\n", buffer);
				}
				if (--nready <= 0) break;      
			}		
		}
	}
}