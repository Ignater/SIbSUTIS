#include <iostream>
#include <vector>
#include <chrono>

__global__ void addVectorsGPU(int* a, int* b, int* result, int size) {
    int tid = threadIdx.x + blockIdx.x * blockDim.x;
    while (tid < size) {
        result[tid] = a[tid] + b[tid];
        tid += blockDim.x * gridDim.x;
    }
}

void addVectorsCPU(int* a, int* b, int* result, int size) {
    for (int i = 0; i < size; ++i) {
        result[i] = a[i] + b[i];
    }
}

int main() {
    const int maxSize = 10000000;
    const int stepSize = 1000000;

    for (int size = stepSize; size <= maxSize; size += stepSize) {
        int* a, * b, * resultCPU, * resultGPU;
        cudaMallocManaged(&a, size * sizeof(int));
        cudaMallocManaged(&b, size * sizeof(int));
        cudaMallocManaged(&resultCPU, size * sizeof(int));
        cudaMallocManaged(&resultGPU, size * sizeof(int));

        

        dim3 blocks(256);
        dim3 threads(256);

        auto startGPU = std::chrono::high_resolution_clock::now();
        addVectorsGPU<<<blocks, threads>>>(a, b, resultGPU, size);
        cudaDeviceSynchronize();
        auto endGPU = std::chrono::high_resolution_clock::now();

        auto startCPU = std::chrono::high_resolution_clock::now();
        addVectorsCPU(a, b, resultCPU, size);
        auto endCPU = std::chrono::high_resolution_clock::now();

        std::chrono::duration<double> durationGPU = endGPU - startGPU;
        std::chrono::duration<double> durationCPU = endCPU - startCPU;

        std::cout << "Time taken by GPU for size " << size << ": " << durationGPU.count() << " seconds\n";
        std::cout << "Time taken by CPU for size " << size << ": " << durationCPU.count() << " seconds\n";

        cudaFree(a);
        cudaFree(b);
        cudaFree(resultCPU);
        cudaFree(resultGPU);
    }

    return 0;
}
