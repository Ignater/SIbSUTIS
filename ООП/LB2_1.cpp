#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <iostream>
using namespace std;
int* genRandArray(int size, int maxValue) {
	int* Arr = new int[size];
	for( int i = 0; i < size; i++)
		Arr[i] = rand()%maxValue + 1;
	return Arr;
}

int** genRandMatrix(int size, int maxValue) {
	int** Arr = new int*[size];
	for (int i = 0; i < size; i++) {
		Arr[i] = genRandArray(size, maxValue);
	}
	return Arr;
}

void print(int* arr, int size) {
	for( int i = 0; i < size; i++) {
		cout<<arr[i]<<"\t";
	}
	cout<<"\n";
}

void printMatrix(int** matrix, int size) {
	for( int i = 0; i < size; i++) {
		print(matrix[i], size);
		cout<<endl;
	}
}

int* FillD(int** matrix, int size, int var) {
	int* arr = new int[size*size];
	int index = 0;
	if (var == 1) {
		for (int j = 0; j < size; j++) {
			for (int i = j; i >= 0; i--) {
				arr[index] = matrix[j-i][i];
				index++;
			}
		}
		for (int j = 1; j < size; j++) {
			for (int i = 0; i < size - j; i++) {
				arr[index] = matrix[j+i][size-1-i];
				index++;
			}
		}
	} else if (var == 2) {
		for (int j = size - 1; j >= 0; j--) {
			for (int i = 0; i < size - j; i++) {
				arr[index] = matrix[i][j+i];
				index++;
			}
		}
		for (int j = 1; j < size; j++) {
			for (int i = 0; i < size - j; i++) {
				arr[index] = matrix[j+i][i];
				index++;
			}
		}
	}
	return arr;
}

int* FillSpiral(int** matrix, int size, int var) {
	int* arr = new int[size*size];
	int index = 0;
	if (var == 1) {
		int line = 0;
		for (int i = 0; i < size; i++) {
			arr[index] = matrix[0][i];
			index++;
		}
		int j = 1, iter = size - 1, i = size - 1;
		while (iter > 0) {
			for (int l = 0; l < 2; l++)
				for (int k = 0; k < iter; k++) {
					arr[index] = matrix[j][i];
					index++;
					if (k == iter - 1)
						line = (line + 1) % 4;
					if (line == 0)
						j++;
					else if (line == 1)
						i--;
					else if (line == 2)
						j--;
					else if (line == 3)
						i++;
				}
			iter--;
		}
	} else if (var == 2) {
		int i = size / 2, j = size / 2, line = 0;
		arr[index] = matrix[j][i];
		index++;
		i--;
		arr[index] = matrix[j][i];
		index++;
		j--;
		arr[index] = matrix[j][i];
		index++;
		i++;
		int iter = 2;
		while (iter < size) {
			for (int l = 0; l < 2; l++)
				for (int k = 0; k < iter; k++) {
					arr[index] = matrix[j][i];
					index++;
					if (k == iter - 1)
						line = (line + 1) % 4;
					if (line == 0)
						i++;
					else if (line == 1)
						j++;
					else if (line == 2)
						i--;
					else if (line == 3)
						j--;
				}
			iter++;
		}
		for (int m = 0; m < size - 1; m++) {
			arr[index] = matrix[j][i];
			index++;
			if (m != size - 2) {
				if (line == 0)
					i++;
				else if (line == 1)
					j++;
				else if (line == 2)
					i--;
				else if (line == 3)
					j--;
			}
		}
	}
	return arr;
}

void deletematrix(int** matrix, int size, int* D) {
	for(int i = 0; i < size; i++) {
		delete[] matrix[i];
	}
	delete[] matrix;
	delete D;
	
}
////
//int* SizeArr1(int size, int maxValue)
//{
//    int* ArrS = new int[size + 1];
//    
//	for( int i = 1; i < size + 1; i++)
//    {
//        ArrS[i] = size;
//        cout<< ArrS[i] <<endl;
//    }
//	
//    return ArrS;
//}

int* genRandArray1(int size, int maxValue)
{
    int* Arr = new int[size + 1];
    for( int i = 1; i < size + 1; i++)
    {
        Arr[i] = rand()%maxValue;
        
    }  

	Arr[0] = size;
    return Arr;
}

void print1(int* arr, int size)
{
	
    //cout<<arr[0]<<": ";
    for( int i = 1; i < arr[0] + 1; i++ )
    {
        cout<<arr[i]<<" ";
    }
	

}

int** genRandMatrix1(int size, int maxValue)
{
    int** Arr = new int*[size];
    for (int i = 0; i < size; i++)
    {
        int n = rand()%size + 1;
        Arr[i] = genRandArray1(n, maxValue);
    }
    return Arr;
}

void printMatrix1(int** matrix, int size)
{
    cout<<size<<endl;
    for( int i = 0; i < size; i++)
    {
        print1(matrix[i], size);
        cout<<endl;
    }
}

void deletematrix1(int** matrix, int size)
{
    for(int i = 0; i < size; i++)
    {
        delete[] matrix[i];
    }
    delete[] matrix;
}
//////
int main() {
	srand(time(NULL));
	//const int size = rand()%10;
	const int size = 3;
	int maxValue = 10;
	int** matrix = genRandMatrix(size, maxValue);
	printMatrix(matrix, size);
	cout<<"\n";
	cout<<"Po levym diagonalyam, nachinaya s levogo verhnego elementa:\n";
	int* D = FillD(matrix, size, 1);
	print(D, size * size);
	cout<<"\n";
	cout<<"Po pravym diagonalyam, nachinaya s pravogo verhnego elementa:\n";
	D = FillD(matrix, size, 2);
	print(D, size * size);
	cout<<"\n";
	cout<<"Po spirali, nachinaya s levogo verhnego elementa:\n";
	D = FillSpiral(matrix, size, 1);
	print(D, size * size);
	cout<<"\n";
	cout<<"Po spirali, nachinaya s central'nogo elementa:\n";
	D = FillSpiral(matrix, size, 2);
	print(D, size * size);
	cout<<"Zadanie 2\n";
	
	//deletematrix(matrix, size, D);

	printf("\n__________________________\n\n");
	
	//printMatrix(matrix, size);
	//deletematrix1(matrix, size);
	
    printf("\n__________________________\n");

//    int** matr = genRandMatrix1(size, maxValue);
//    printMatrix1(matr, size);
//    deletematrix1(matr, size);


	int size1 = rand()%10 + 1;
    //int size1 = 4;
	int* arr = genRandArray1(size1, maxValue);
    
    //SizeArr1(arr, maxValue);
    
    print1(arr, size1);
    delete[] arr;
    printf("\n__________________________\n");

    int** matrix1 = genRandMatrix1(size1, maxValue);
    printMatrix1(matrix1, size1);
    deletematrix1(matrix1, size1);




}