#include <iostream>
#include <string>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netdb.h>
#include <netinet/in.h>
#include <cstring>
#include <thread>
#include <mutex>

int DEFAULT_PORT;

#define BUFFER_SIZE 1024
//#define SERVER_IP "127.0.0.1"

using namespace std;

void working(int client)
{
    char buffer[BUFFER_SIZE];
    while(true)
    {
        //cout  << endl; 
        fgets(buffer, sizeof(buffer), stdin);
        if (send(client, buffer, BUFFER_SIZE, 0) < 0)
        {
            cout << "ERROR sending message" << endl;
            //break;
        };
    }
}

int main(int argc, char const* argv[])
{
    int client;

    struct sockaddr_in server_address;

    DEFAULT_PORT = atoi(argv[2]);

    client = socket(AF_INET, SOCK_STREAM, 0);

     if (client < 0)
    {
        cout << "SERVER ERROR: establishing socket error";
        exit(0);
    }

    cout << "SERVER: Socket for server was successfully created\n";

    server_address.sin_port = htons(DEFAULT_PORT);
    server_address.sin_family = AF_INET;
    if (inet_aton(argv[1], &server_address.sin_addr) > 0)
{
	cout << inet_ntoa(server_address.sin_addr) << endl;
	//return -1;
}
    //server_address.sin_addr.s_addr = htons(INADDR_ANY);

    cout << "-> Client socket created\n";

    //int ret = connect(client, reinterpret_cast<const struct sockaddr*>(&server_address),
     //   sizeof(server_address));
	int ret = connect(client, (struct sockaddr*)&server_address, sizeof(sockaddr_in));
    if(ret < 0)
    {
        cout << "Connection to server " << inet_ntoa(server_address.sin_addr) <<
        " with port number: " << DEFAULT_PORT << "\n";
    }

    char buffer[BUFFER_SIZE];
    cout << "Waiting for server information...\n";

    //recv(client, buffer, BUFFER_SIZE, 0);
    cout << "-> Connection established\n";

    thread thr(working, client);
    thr.detach();

    int rec;


    while(rec = recv(client, buffer, BUFFER_SIZE, 0))
    {
        if (rec >= 0)
        {
            cout << buffer << endl;
        }
        if (strcmp(buffer, "Server overflowed") == 0)
        {
            break;
        }
    }

    // while(true)
    // {
    //     cout << "Client...\n";
    //     fgets(buffer, sizeof(buffer), stdin);
    //     if (send(client, buffer, BUFFER_SIZE, 0) < 0)
    //     {
    //         cout << "ERROR sending message" << endl;
    //         //break;
    //     };
    //     //cout << "Server: \n";
    //     //recv(client, buffer, BUFFER_SIZE, 0);
    //     //cout << buffer;
    //     //cout << endl;
    // }
    cout << "Server down" << endl;
    close(client);

    return 0;
}
