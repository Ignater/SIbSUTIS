#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 12
#define M 3
#define BLOCK_SIZE 4

// CUDA ядро для копирования массива a в массив b
__global__ void copyArrayA(int *a, int *b, int n, int m) {
    int idx = blockIdx.x * blockDim.x + threadIdx.x;
    int row = idx / m;
    int col = idx % m;
    int offset = col * n / m + row;
    b[idx] = a[offset];
}

// CUDA ядро для копирования массива b в массив a
__global__ void copyArrayB(int *a, int *b, int n, int m) {
    int idx = blockIdx.x * blockDim.x + threadIdx.x;
    int row = idx / m;
    int col = idx % m;
    int offset = col * n + row;
    b[idx] = a[offset];
}

// Функция для измерения времени на CPU
double cpuSecond() {
    struct timespec tp;
    clock_gettime(CLOCK_REALTIME, &tp);
    return ((double)tp.tv_sec + (double)tp.tv_nsec * 1.e-9);
}

int main() {
    int a[N], b[N];

    // Заполнение массива a
    for (int i = 0; i < N; ++i) {
        a[i] = i;
    }

    printf("Array a:\n");
    for (int i = 0; i < N; ++i) {
        printf("%d ", a[i]);
        if ((i + 1) % BLOCK_SIZE == 0) {
            printf("\n");
        }
    }
    printf("\n");

    int *d_a, *d_b;

    cudaEvent_t startA, stopA;
    cudaEventCreate(&startA);
    cudaEventCreate(&stopA);

    cudaEvent_t startB, stopB;
    cudaEventCreate(&startB);
    cudaEventCreate(&stopB);

    cudaMalloc((void**)&d_a, N * sizeof(int));
    cudaMalloc((void**)&d_b, N * sizeof(int));

    cudaMemcpy(d_a, a, N * sizeof(int), cudaMemcpyHostToDevice);

    // Измерение времени на процессоре
    double start_cpu = cpuSecond();
    cudaMemcpy(b, d_a, N * sizeof(int), cudaMemcpyDeviceToHost);
    double end_cpu = cpuSecond();

    printf("Time taken to copy on CPU: %.6f seconds\n", end_cpu - start_cpu);

    // Измерение времени для копирования из массива a в массив b на GPU
    cudaEventRecord(startA);
    copyArrayA<<<M, BLOCK_SIZE>>>(d_a, d_b, N, M);
    cudaEventRecord(stopA);
    cudaEventSynchronize(stopA);

    // Измерение времени для копирования из массива b в массив a на GPU
    cudaEventRecord(startB);
    copyArrayB<<<M, BLOCK_SIZE>>>(d_b, d_a, N, M);
    cudaEventRecord(stopB);
    cudaEventSynchronize(stopB);

    // Вычисление и вывод времени копирования из массива a в массив b на GPU
    float millisecondsA = 0;
    cudaEventElapsedTime(&millisecondsA, startA, stopA);
    printf("Time taken to copy from array a to array b on GPU: %.6f milliseconds\n", millisecondsA);

    // Вычисление и вывод времени копирования из массива b в массив a на GPU
    float millisecondsB = 0;
    cudaEventElapsedTime(&millisecondsB, startB, stopB);
    printf("Time taken to copy from array b to array a on GPU: %.6f milliseconds\n", millisecondsB);

    cudaMemcpy(b, d_b, N * sizeof(int), cudaMemcpyDeviceToHost);

    cudaFree(d_a);
    cudaFree(d_b);

    printf("Array b:\n");
    for (int i = 0; i < N; ++i) {
        printf("%d ", b[i]);
        if ((i + 1) % M == 0) {
            printf("\n");
        }
    }
    printf("\n");

    return 0;
}
