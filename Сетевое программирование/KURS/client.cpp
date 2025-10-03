#include <iostream>
#include <cstring>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>

#define MAXLINE 1024

int main() {
    int sockfd;
    char buffer[MAXLINE];
    struct sockaddr_in servaddr;

    std::string server_ip;
    int server_port;
    std::string nickname;

    std::cout << "Введите IP-адрес сервера: ";
    std::cin >> server_ip;
    std::cout << "Введите порт сервера: ";
    std::cin >> server_port;
    std::cout << "Введите ваш никнейм: ";
    std::cin >> nickname;

    // Создание UDP сокета
    if ((sockfd = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    memset(&servaddr, 0, sizeof(servaddr));

    // Заполнение информации о сервере
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(server_port);
    if (inet_pton(AF_INET, server_ip.c_str(), &servaddr.sin_addr) <= 0) {
        perror("Invalid address/ Address not supported");
        return -1;
    }

    socklen_t len = sizeof(servaddr);
    int n;

    // Отправка никнейма серверу
    sendto(sockfd, nickname.c_str(), nickname.size(), MSG_CONFIRM, (const struct sockaddr *)&servaddr, len);

    while (true) {
        n = recvfrom(sockfd, buffer, MAXLINE, MSG_WAITALL, (struct sockaddr *)&servaddr, &len);
        buffer[n] = '\0';
        std::string message(buffer);

        std::cout << "Server: " << message << std::endl;

        if (message == "Игра окончена. Сервер отключается. Всем пока ;*") {
            break;
        }

        if (message.find("Ваш ход") != std::string::npos) {
            std::string guess;
            std::cout << "Введите число: ";
            std::cin >> guess;

            sendto(sockfd, guess.c_str(), guess.size(), MSG_CONFIRM, (const struct sockaddr *)&servaddr, len);
        }
    }

    close(sockfd);
    return 0;
}

