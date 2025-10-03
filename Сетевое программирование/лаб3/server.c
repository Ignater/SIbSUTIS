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
#include <wait.h>
#include <sys/syscall.h>

using namespace std;

typedef struct sockaddr* saddrp;

#define BUFLEN 1002

struct pthargs
{
    int sock;
};

void *BuffWork(void *sockClient);
void reaper(int sig);

pthread_mutex_t st_mutex;

int main(int argc, char const *argv[])
{
     int servPid = getpid();
     cout << "Pid сервера: " << servPid << endl;
     signal(SIGCHLD, reaper);
     pthread_t tid;
     int i = 0;
     pthread_mutex_init(&st_mutex,0);
     struct sockaddr_in src_addr ={};
     socklen_t addr_len = sizeof(struct sockaddr_in);
     
     int sockMain,sockClient;
     if ((sockMain = socket(AF_INET,SOCK_STREAM,0)) < 0)
     {
          perror("Сервер не в состоянии открыть сокет.");
          exit(1);
     }
    
     struct sockaddr_in addr = {};
     bzero( (char *) &addr, sizeof( addr ) );
     addr.sin_family = AF_INET;
     addr.sin_addr.s_addr = inet_addr("127.0.0.1");
     //addr.sin_port = htons(0);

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
        pthargs args;
        args.sock = sockClient;
        pthread_create(&tid,0,BuffWork,(void *)&args);
     }
     close(sockMain);
     pthread_mutex_destroy(&st_mutex);
     return 0;
}

void *BuffWork(void *sockClient)
{  
    pthargs *args = (pthargs *)sockClient; 
    int sock = args->sock;
    pid_t pid = getpid();
    pid_t spid = syscall(SYS_gettid);
    for(;;)
    {        
        char buf[BUFLEN];
        bzero(buf,BUFLEN);
        int msgLength;
        if((msgLength= recv(sock, buf, BUFLEN, 0))<0)
        {
            exit(1);
        }
        if(!strcmp(buf, "end")  || msgLength == 0) 
        {
            break;
        }
        pthread_mutex_lock(&st_mutex);
        ofstream out("message.txt", ios::app);
        cout << "Pid сервера: " << pid << "\n";
        cout << "Pid потока: " << spid << "\n";
        printf("Клиент:\n");
        printf("Сокет клиента: %d\n", sock);
        printf("Сообщение: %s\n\n", buf);
        out << "Сокет клиента: "<< sock << "\nСообщение: " << buf <<"\n\n";
        pthread_mutex_unlock(&st_mutex);
    }
    close(sock);
    pthread_exit(0);
    
    return NULL;
}

void reaper(int sig)
{
    int status;
    while (wait3(&status,WNOHANG,(struct rusage*)0)>=0);
}