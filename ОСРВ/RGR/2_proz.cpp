#include <iostream>
#include <pthread.h>
#include <vector>
#include <unistd.h>
#include <atomic>
#include <sched.h>

// Глобальная переменная для отслеживания порядка выполнения
std::atomic<int> executionOrder(1);

// Функция, исполняемая каждой нитью
void* threadFunction(void* arg) {
    int threadId = *reinterpret_cast<int*>(arg);
    delete reinterpret_cast<int*>(arg); // Освобождение памяти для аргумента

    // Фиксация порядка выполнения
    int order = executionOrder.fetch_add(1);

    // Вывод информации о нити
    std::cout << "Thread " << threadId << " executed with order " << order << std::endl;

    // Дать время другим нитям
    sched_yield();

    return nullptr;
}

int main() {
    const int numThreads = 5; // Количество нитей
    std::vector<pthread_t> threads;

    std::cout << "Main thread: creating " << numThreads << " threads." << std::endl;

    // Создание нитей
    for (int i = 0; i < numThreads; ++i) {
        pthread_t thread;
        int* threadId = new int(i + 1); // Динамическое выделение памяти для передачи ID
        int result = pthread_create(&thread, nullptr, threadFunction, threadId);
        if (result != 0) {
            std::cerr << "Failed to create thread " << i + 1 << ": " << strerror(result) << std::endl;
            return 1;
        }
        threads.push_back(thread);

        // Искусственная задержка, чтобы посмотреть порядок предоставления процессора
        usleep(1000); // Задержка в 1 мс
    }

    // Ожидание завершения всех нитей
    for (auto& thread : threads) {
        pthread_join(thread, nullptr);
    }

    std::cout << "All threads have finished execution." << std::endl;

    return 0;
}
