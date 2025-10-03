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
#include <vector>

#define BUFFER_SIZE 1024

using namespace std;

mutex mut;

int for_id;
int number_of_clients;
int DEFAULT_PORT;
int player_to_turn;

int matches_left;

bool game_start;
vector<int> clientsHandle;
vector<int> id_s;
vector<int> start_handle;
vector<int> start_id;

// 1 2

void handleClient(int server)
{
    clientsHandle.push_back(server);
    id_s.push_back(for_id);
    for_id++;
    if (clientsHandle.size() > 2)
    {
        mut.lock();
        char* overflow_message = "Server overflowed";
        int temp = for_id - 1;
        cout << "Client # " << temp << " left from the server" << endl;
        send(server, overflow_message, BUFFER_SIZE, 0);
        clientsHandle.pop_back();
        id_s.pop_back();
        number_of_clients--;
        mut.unlock();
        return;
    }
    char buffer[BUFFER_SIZE];
     while(true)
        {
        int rec = recv(server, buffer, BUFFER_SIZE, 0);
        if (rec > 0)
        {
            int temp;
            mut.lock();
            for (int i = 0; i < clientsHandle.size(); i++)
            {
                if (server == clientsHandle[i])
                {
                    temp = id_s[i];
                }
            }
            mut.unlock();
            cout << "Client with id " << temp << " send" << endl;
            cout << buffer;
            cout << endl;
            //cout << "GAME BEGIN?" << endl;
            //cout << buffer << endl;
            int number = atoi(buffer);

            if (number == 0 && !game_start)
            {
                mut.lock();
                int temp2;
                bool flag_no_duplicate = true;
                for (int i = 0; i < start_handle.size(); i++)
                {
                    if (server == start_handle[i])
                    {
                        flag_no_duplicate = false;
                        break;
                    }
                }
                if (flag_no_duplicate)
                {
                    int temp3;
                    for (int i = 0; i < clientsHandle.size(); i++)
                    {  
                        if (server == clientsHandle[i])
                        {
                            start_handle.push_back(server);
                            start_id.push_back(id_s[i]);
                            break;
                        }
                    }
                }
                mut.unlock();
            }
            if (start_handle.size() == 2 && !game_start)
            {
                matches_left = 100;
                string s = to_string(matches_left);
                char const *pchar = s.c_str();
                //char* tempo = matches_left.c_str();
                //buffer = p;
                //buffer = matches_left;
                for (int i = 0; i < start_handle.size(); i++)
                {
                    send(start_handle[i], "Game is started", BUFFER_SIZE, 0);
                    send(start_handle[i], "Matches left", BUFFER_SIZE, 0);
                    send(start_handle[i], pchar, BUFFER_SIZE, 0);
                }
                cout << "GAME BEGIN" << endl;
                cout << "Matches left" << endl;
                cout << matches_left << endl;
                player_to_turn = 0;
                game_start = true;
                send(start_handle[player_to_turn], "YOUR TURN", BUFFER_SIZE, 0);
            }  /////////////////////////////////////////////////////// game ///////////////////////////////////////////

            if ((number > 10 || number < 1 || number > matches_left) && game_start && (start_handle[player_to_turn] == server))
            {
                send(server, "Too much matches", BUFFER_SIZE, 0);
            }
            if (game_start && (start_handle[player_to_turn] == server) && number > 0 && number < 11 && number <= matches_left)
            {
                matches_left -= number;
                if (matches_left == 0)
                {
                    send(start_handle[player_to_turn], "YOU LOSE", BUFFER_SIZE, 0);
                    if (player_to_turn == 0)
                    {
                        send(start_handle[1], "YOU WON", BUFFER_SIZE, 0);
                        cout << "Game is finished, winner player # " << start_id[1] << endl;
                    }
                    else
                    { 
                        send(start_handle[0], "YOU WON", BUFFER_SIZE, 0);
                        cout << "Game is finished, winner player # " << start_id[0] << endl;
                    }
                    mut.lock();
                    for (int i = 0; i < start_id.size(); i++)
                    {
                        start_id.pop_back();
                        start_handle.pop_back();
                    }
                    mut.unlock();
                    game_start = false;
                }
                else
                {
                string s = to_string(matches_left);
                char const *pchar = s.c_str();
                send(start_handle[player_to_turn], "----------- ", BUFFER_SIZE, 0);
                send(start_handle[player_to_turn], "Matches left", BUFFER_SIZE, 0);
                send(start_handle[player_to_turn], pchar, BUFFER_SIZE, 0);
                //send(start_handle[player_to_turn], "WAIT YOUR TURN", BUFFER_SIZE, 0);
                cout << "Matches left = " << matches_left << endl;
                if (player_to_turn == 0)
                {
                    player_to_turn = 1;
                    send(start_handle[player_to_turn], "*NOW IS YOUR TURN*", BUFFER_SIZE, 0);
                    send(start_handle[player_to_turn], "Matches left", BUFFER_SIZE, 0);
                    send(start_handle[player_to_turn], pchar, BUFFER_SIZE, 0);
                }
                else
                {
                    player_to_turn = 0;
                    send(start_handle[player_to_turn], "*NOW IS YOUR TURN*", BUFFER_SIZE, 0);
                    send(start_handle[player_to_turn], "Matches left", BUFFER_SIZE, 0);
                    send(start_handle[player_to_turn], pchar, BUFFER_SIZE, 0);
                }
                }

            }
            //send(server, buffer, BUFFER_SIZE, 0);
        }
        else if(rec == 0)
        {
            mut.lock();
            int temp;
            for (int i = 0; i < clientsHandle.size(); i++)
            {
                if (server == clientsHandle[i])
                {
                    temp = i;
                    break;
                }
            }
            for (int i = 0; i < start_handle.size(); i++)
            {
                if (server == start_handle[i])
                {
                    start_handle.erase(start_handle.begin() + i);
                    start_id.erase(start_id.begin() + i);
                    break;
                }
            }
            if (game_start)
            {
                for (int i = 0; i < start_handle.size(); i++)
                {
                    send(start_handle[i], "Game is finished, you won!", BUFFER_SIZE, 0);
                    cout << "Game is finished, winner is player # " << start_id[i] << endl;
                }
                game_start = false;
            }
            cout << "Client # " << id_s[temp] << " left from the server" << endl;
            clientsHandle.erase(clientsHandle.begin() + temp);
            id_s.erase(id_s.begin() + temp);
            number_of_clients--;
            mut.unlock();
            return;
        }
    }
}


int main(int argc, char const* argv[])
{
    int client;
    int server;
    DEFAULT_PORT = atoi(argv[1]);
    struct sockaddr_in server_address;

    client = socket(AF_INET, SOCK_STREAM, 0);
    if (client < 0)
    {
        cout << "SERVER ERROR: establishing socket error";
        exit(0);
    }

    cout << "SERVER: Socket for server was successfully created\n";

    server_address.sin_port = htons(DEFAULT_PORT);
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = htons(INADDR_ANY);
    int ret = bind(client, reinterpret_cast<struct sockaddr*>(&server_address), 
    sizeof(server_address));
    
    if (ret < 0)
    {
        cout << "SERVER ERROR" << endl;
        return 0;
    }

    socklen_t size = sizeof(server_address);

    cout << "Listening clients...\n" << endl;
    listen(client, 1);

    number_of_clients = 0;
    for_id = 0;
    bool exit_flag;
    game_start = false;
    while(true)
    {
        server = accept(client, nullptr, nullptr);
        if (server < 0)
        {
            cout << "SERVER ERROR: Can't accepting client\n";
        }
        else
        {
            number_of_clients++;
            cout << "New client! Current number of clients: " << number_of_clients << endl;
            thread thread(handleClient, server);
            thread.detach();
        }

    }

    // server = accept(client, reinterpret_cast<struct sockaddr*>(&server_address), &size);
    // if (server < 0)
    // {
    //     cout << "SERVER ERROR: Can't accepting client\n";
    // }

    // char buffer[BUFFER_SIZE];

    // while(server > 0)
    // {
    //     strcpy(buffer, "-> Server connected\n");
    //     send(server, buffer, BUFFER_SIZE, 0);
    //     cout << "-> Connected to the client #1" << endl;
    //     while(true)
    //     {
    //     cout << "Server: \n";
    //     //cin.getline(buffer, BUFFER_SIZE);
    //     //send(server, buffer, BUFFER_SIZE, 0);
    //     cout << "Client: \n";
    //     recv(server, buffer, BUFFER_SIZE, 0);
    //     cout << buffer;
    //     cout << endl;
    // }

    return 0;
}
