#include <iostream>
#include <cstring>
#include <cstdlib>
#include <ctime>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#include <vector>
#include <map>

#define PORT 8080
#define MAXLINE 1024

struct ClientInfo {
    std::string nickname;
    struct sockaddr_in address;
};

int main() {
    int sockfd;
    char buffer[MAXLINE];
    struct sockaddr_in servaddr, cliaddr;

    // Создание UDP сокета
    if ((sockfd = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    memset(&servaddr, 0, sizeof(servaddr));
    memset(&cliaddr, 0, sizeof(cliaddr));

    // Заполнение информации о сервере
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(PORT);

    // Привязка сокета с серверным адресом
    if (bind(sockfd, (const struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Получение и вывод IP-адреса и порта сервера
    char server_ip[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &servaddr.sin_addr, server_ip, INET_ADDRSTRLEN);
    std::cout << "Серевер запущен на IP: " << server_ip << " Порт: " << PORT << std::endl;

    srand(time(0));
    int secretNumber = rand() % 1000 + 1;
    std::cout << "Server: Загаданное число: " << secretNumber << std::endl;

    int n;
    socklen_t len = sizeof(cliaddr);

    std::vector<ClientInfo> clients;
    std::map<std::string, struct sockaddr_in> clientAddresses;

    // Запрос количества игроков у администратора
    int maxClients;
    std::cout << "Введите количество игроков: ";
    std::cin >> maxClients;
    std::cout << "Ожидание подключения " << maxClients << " клиентов..." << std::endl;

    // Регистрация клиентов
    while (clients.size() < maxClients) {
        n = recvfrom(sockfd, buffer, MAXLINE, MSG_WAITALL, (struct sockaddr *)&cliaddr, &len);
        buffer[n] = '\0';
        std::string nickname(buffer);
        std::cout << "Client подключен: " << nickname << std::endl;

        ClientInfo newClient;
        newClient.nickname = nickname;
        newClient.address = cliaddr;
        clients.push_back(newClient);
        clientAddresses[nickname] = cliaddr;

        std::string welcomeMessage = "Добро пожаловать, " + nickname + "! Ожидайте начала игры ;)";
        sendto(sockfd, welcomeMessage.c_str(), welcomeMessage.size(), MSG_CONFIRM, (const struct sockaddr *)&cliaddr, len);

        // Уведомление всех клиентов о новом подключении
        std::string connectMessage = nickname + " присоединился к игре.";
        for (const ClientInfo& client : clients) {
            sendto(sockfd, connectMessage.c_str(), connectMessage.size(), MSG_CONFIRM, (const struct sockaddr *)&client.address, len);
        }
    }

    // Уведомление клиентов о начале игры
    std::string startMessage = "Игра начинается! Всем удачи :*";
    for (const ClientInfo& client : clients) {
        sendto(sockfd, startMessage.c_str(), startMessage.size(), MSG_CONFIRM, (const struct sockaddr *)&client.address, len);
    }

    int currentPlayer = 0;

    while (true) {
        const ClientInfo& client = clients[currentPlayer];
        cliaddr = client.address;

        std::string prompt = "Ваш ход, " + client.nickname;
        sendto(sockfd, prompt.c_str(), prompt.size(), MSG_CONFIRM, (const struct sockaddr *)&cliaddr, len);

        n = recvfrom(sockfd, buffer, MAXLINE, MSG_WAITALL, (struct sockaddr *)&cliaddr, &len);
        buffer[n] = '\0';
        int guessedNumber = atoi(buffer);
        std::string guessMessage = client.nickname + " предположил: " + std::to_string(guessedNumber);
        std::cout << guessMessage << std::endl;

        // Трансляция сообщения всем клиентам
        for (const ClientInfo& c : clients) {
            sendto(sockfd, guessMessage.c_str(), guessMessage.size(), MSG_CONFIRM, (const struct sockaddr *)&c.address, len);
        }

        std::string response;
        if (guessedNumber < secretNumber) {
            response = "Больше";
        } else if (guessedNumber > secretNumber) {
            response = "Меньше";
        } else {
            response = "Правильно!!!";
            for (const ClientInfo& c : clients) {
                sendto(sockfd, response.c_str(), response.size(), MSG_CONFIRM, (const struct sockaddr *)&c.address, len);
            }
            break;
        }

        for (const ClientInfo& c : clients) {
            sendto(sockfd, response.c_str(), response.size(), MSG_CONFIRM, (const struct sockaddr *)&c.address, len);
        }

        currentPlayer = (currentPlayer + 1) % clients.size();
    }

    std::string endMessage = "Игра окончена. Сервер отключается. Всем пока ;*";
    for (const ClientInfo& client : clients) {
        sendto(sockfd, endMessage.c_str(), endMessage.size(), MSG_CONFIRM, (const struct sockaddr *)&client.address, len);
    }

    close(sockfd);
    return 0;
}

