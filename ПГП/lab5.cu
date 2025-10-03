#include <iostream>
#include <cstdlib>
#include <cuda_runtime.h>

#define N 1024
#define K 1024

__global__ void transpose_no_shared(float *input, float *output) {
    int idx = threadIdx.x + blockIdx.x * blockDim.x;
    int idy = threadIdx.y + blockIdx.y * blockDim.y;
    
    if (idx < N && idy < K) {
        output[idx * K + idy] = input[idy * N + idx];
    }
}

__global__ void transpose_shared(float *input, float *output) {
    __shared__ float tile[32][32];
    int idx = threadIdx.x + blockIdx.x * blockDim.x;
    int idy = threadIdx.y + blockIdx.y * blockDim.y;
    int xIndex = blockIdx.x * blockDim.x + threadIdx.x;
    int yIndex = blockIdx.y * blockDim.y + threadIdx.y;
    
    if (idx < N && idy < K) {
        tile[threadIdx.x][threadIdx.y] = input[yIndex * N + xIndex];
        __syncthreads();
        output[xIndex * K + yIndex] = tile[threadIdx.x][threadIdx.y];
    }
}

__global__ void transpose_shared_bank_conflict(float *input, float *output) {
    __shared__ float tile[32][33];
    int idx = threadIdx.x + blockIdx.x * blockDim.x;
    int idy = threadIdx.y + blockIdx.y * blockDim.y;
    int xIndex = blockIdx.x * blockDim.x + threadIdx.x;
    int yIndex = blockIdx.y * blockDim.y + threadIdx.y;
    
    if (idx < N && idy < K) {
        tile[threadIdx.x][threadIdx.y] = input[yIndex * N + xIndex];
        __syncthreads();
        output[xIndex * K + yIndex] = tile[threadIdx.x][threadIdx.y];
    }
}

int main() {
    float *h_input, *h_output, *d_input, *d_output;
    int size = N * K * sizeof(float);

    // Allocate memory on host
    h_input = (float*)malloc(size);
    h_output = (float*)malloc(size);

    // Initialize input matrix
    for (int i = 0; i < N * K; ++i) {
        h_input[i] = i;
    }

    // Allocate memory on device
    cudaMalloc(&d_input, size);
    cudaMalloc(&d_output, size);

    // Copy input matrix from host to device
    cudaMemcpy(d_input, h_input, size, cudaMemcpyHostToDevice);

    // Define grid and block dimensions
    dim3 blockSize(32, 32);
    dim3 gridSize((N + blockSize.x - 1) / blockSize.x, (K + blockSize.y - 1) / blockSize.y);

    // Timing without shared memory
    cudaEvent_t start, stop;
    cudaEventCreate(&start);
    cudaEventCreate(&stop);

    cudaEventRecord(start);
    transpose_no_shared<<<gridSize, blockSize>>>(d_input, d_output);
    cudaEventRecord(stop);
    cudaEventSynchronize(stop);

    float milliseconds = 0;
    cudaEventElapsedTime(&milliseconds, start, stop);
    std::cout << "Transpose without shared memory: " << milliseconds << " ms" << std::endl;

    // Timing with shared memory
    cudaEventRecord(start);
    transpose_shared<<<gridSize, blockSize>>>(d_input, d_output);
    cudaEventRecord(stop);
    cudaEventSynchronize(stop);

    milliseconds = 0;
    cudaEventElapsedTime(&milliseconds, start, stop);
    std::cout << "Transpose with shared memory: " << milliseconds << " ms" << std::endl;

    // Timing with shared memory and bank conflict
    cudaEventRecord(start);
    transpose_shared_bank_conflict<<<gridSize, blockSize>>>(d_input, d_output);
    cudaEventRecord(stop);
    cudaEventSynchronize(stop);

    milliseconds = 0;
    cudaEventElapsedTime(&milliseconds, start, stop);
    std::cout << "Transpose with shared memory and bank conflict: " << milliseconds << " ms" << std::endl;

    // Copy output matrix from device to host
    cudaMemcpy(h_output, d_output, size, cudaMemcpyDeviceToHost);

    // Free memory
    free(h_input);
    free(h_output);
    cudaFree(d_input);
    cudaFree(d_output);

    return 0;
}
