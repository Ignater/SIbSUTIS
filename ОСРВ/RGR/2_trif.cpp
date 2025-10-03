#include <iostream>
#include <pthread.h>
#include <vector>
#include <errno.h>
#include <unistd.h>

// Функция, исполняемая каждым потоком
void* threadFunction(void* arg) {
    // Поток будет находиться в состоянии ожидания
    while (true) {
        sleep(1);
    }
    return nullptr;
}

int main() {
    std::vector<pthread_t> threads; // Вектор для хранения идентификаторов потоков
    size_t threadCount = 0;

    while (true) {
        pthread_t thread;
        int result = pthread_create(&thread, nullptr, threadFunction, nullptr);
        if (result != 0) { // Ошибка создания потока
            if (result == EAGAIN) {
                std::cerr << "Достигнут лимит ресурсов для создания новых потоков." << std::endl;
            } else {
                std::cerr << "Ошибка создания потока: " << strerror(result) << std::endl;
            }
            break;
        }
        threads.push_back(thread);
        ++threadCount;
    }

    std::cout << "Максимальное количество одновременно запущенных потоков: " << threadCount << std::endl;

    // Завершение созданных потоков
    for (auto& thread : threads) {
        pthread_cancel(thread); // Отмена потока
        pthread_join(thread, nullptr); // Ожидание завершения потока
    }

    return 0;
}
