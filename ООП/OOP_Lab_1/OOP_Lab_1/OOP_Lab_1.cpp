#include <iostream>
#include <stdlib.h>
#include <time.h>
using namespace std;

int* genRandArray(int size, int maxValue)
{
    int* Arr = new int[size + 1];
    for (int i = 0; i < size + 1; i++)
    {
        Arr[i] = rand() % maxValue;
    }
    Arr[0] = size;
    return Arr;
}

void print(int* arr)
{

    cout << arr[0] << ": ";
    for (int i = 1; i < arr[0] + 1; i++)
    {
        cout << arr[i] << " ";
    }
}

int** genRandMatrix(int size, int maxValue)
{
    int** Arr = new int* [size];
    for (int i = 0; i < size; i++)
    {
        int n = rand() % size + 1;
        Arr[i] = genRandArray(n, maxValue);
    }
    return Arr;
}

void printMatrix(int** matrix, int size)
{
    cout << size << endl;
    for (int i = 0; i < size; i++)
    {
        print(matrix[i]);
        cout << endl;
    }
}

void deletematrix(int** matrix, int size)
{
    for (int i = 0; i < size; i++)
    {
        delete[] matrix[i];
    }
    delete[] matrix;
}
int main()
{
    srand(time(NULL));
    int size = rand() % 10 + 1;
    int maxValue = 100;
    int* arr = genRandArray(size, maxValue);
    print(arr);
    delete[] arr;
    printf("\n__________________________\n");

    int** matrix = genRandMatrix(size, maxValue);
    printMatrix(matrix, size);
    deletematrix(matrix, size);

}
