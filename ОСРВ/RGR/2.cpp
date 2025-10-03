#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sched.h>
#include <unistd.h>
#include <semaphore.h>

sem_t semaphore;

void* thread_function(void* arg) {
    int priority = *(int*)arg;
    printf("Thread with priority %d starts\n", priority);
    for (int i = 0; i < 2; i++) {
        sem_wait(&semaphore);
		printf("Thread with priority %d works (step %d) (id = %d)\n", priority, i + 1, pthread_self());
    }
    printf("Thread with priority %d ends\n", priority);
    return NULL;
}

int main() {
    sem_init(&semaphore, 0, 0);
    pthread_t threads[3];
    pthread_attr_t attr;
    struct sched_param param;
    int priorities[3] = {20, 10, 10}; 
    int dynamic_priority = 10;
    pthread_attr_init(&attr);
    if (pthread_attr_setschedpolicy(&attr, SCHED_FIFO) != 0) {
        perror("error setting SCHED_FIFO");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < 3; i++) {
        param.sched_priority = priorities[i];
        if (pthread_attr_setschedparam(&attr, &param) != 0) {
            perror("error setting params");
            exit(EXIT_FAILURE);
        }
        if (pthread_create(&threads[i], &attr, thread_function, &priorities[i]) != 0) {
            perror("error creating threads");
            exit(EXIT_FAILURE);
        }
    }

	sem_post(&semaphore);
	sem_post(&semaphore);
	sem_post(&semaphore);

    param.sched_priority = dynamic_priority;
    if (pthread_setschedparam(threads[0], SCHED_FIFO, &param) != 0) {
        perror("error changing priority");
        exit(EXIT_FAILURE);
    }
    
    printf("Changed priority to %d\n", dynamic_priority);
    
	sem_post(&semaphore);
	sem_post(&semaphore);
	sem_post(&semaphore);

    for (int i = 0; i < 3; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_attr_destroy(&attr);

    return 0;
}

