
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// register functions
int *createArray(int n);
void fillArray(int *array, int n);
void printArray(int *array, int n);
void freeArray(int *array);
void findMinElement(int *array, int n);
void findMaxElement(int *array, int n);
void calculateAverage(int *array, int n);
void bubbleSort(int *array, int n);
int **create2DArray(int n, int m);
void fill2DArray(int **array, int n, int m);
void print2DArray(int **array, int n, int m);
void free2DArray(int **array, int n);
void calculateSumOfEachRow(int **array, int n, int m);
void findMaxValueIn2DArray(int **array, int n, int m);

int main(void) {
  int *exersize_1;
  exersize_1 = createArray(10);
  // print array
  printArray(exersize_1, 10);
  findMinElement(exersize_1, 10);
  findMaxElement(exersize_1, 10);
  calculateAverage(exersize_1, 10);
  bubbleSort(exersize_1, 10);
  printArray(exersize_1, 10);
  freeArray(exersize_1);
  int **exersize_2;
  exersize_2 = create2DArray(10, 10);
  fill2DArray(exersize_2, 10, 10);
  print2DArray(exersize_2, 10, 10);
  calculateSumOfEachRow(exersize_2, 10, 10);
  findMaxValueIn2DArray(exersize_2, 10, 10);
  free2DArray(exersize_2, 10);
  return 0;
}

// function that return array of size N with random values
int *createArray(int n) {
  int *array = (int *)malloc(n * sizeof(int));
  fillArray(array, n);
  return array;
}

void fillArray(int *array, int n) {
  for (int i = 0; i < n; i++) {
    array[i] = rand() % 100;
  }
}

// function that print array
void printArray(int *array, int n) {
  for (int i = 0; i < n; i++) {
    printf("%d ", array[i]);
  }
  printf("\n");
}

// function that free array
void freeArray(int *array) { free(array); }

void findMinElement(int *array, int n) {
  int min = array[0];
  for (int i = 1; i < n; i++) {
    if (array[i] < min) {
      min = array[i];
    }
  }
  printf("Min element: %d\n", min);
}

void findMaxElement(int *array, int n) {
  int max = array[0];
  for (int i = 1; i < n; i++) {
    if (array[i] > max) {
      max = array[i];
    }
  }
  printf("Max element: %d\n", max);
}

void calculateAverage(int *array, int n) {
  // 7 49 73 58 30 72 44 78 23 9
  int sum = 0;
  for (int i = 0; i < n; i++) {
    sum = sum + array[i];
  }
  printf("Average: %d\n", sum / n);
}

void bubbleSort(int *array, int n) {
  for (int i = 0; i < n - 1; i++) {
    for (int j = 0; j < n - i - 1; j++) {
      if (array[j] > array[j + 1]) {
        int temp = array[j];
        array[j] = array[j + 1];
        array[j + 1] = temp;
      }
    }
    printArray(array, n);
  }
}

// functiion that create 2D array
int **create2DArray(int n, int m) {
  int **array = (int **)malloc(n * sizeof(int *));
  for (int i = 0; i < n; i++) {
    array[i] = (int *)malloc(m * sizeof(int));
  }
  return array;
}

// function that fill 2D array with random values
void fill2DArray(int **array, int n, int m) {
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < m; j++) {
      array[i][j] = rand() % 100;
    }
  }
}

// function that print 2D array
void print2DArray(int **array, int n, int m) {
  for (int i = 0; i < n; i++) {
    printArray(array[i], m);
  }
}

// function that free 2D array
void free2DArray(int **array, int n) {
  for (int i = 0; i < n; i++) {
    freeArray(array[i]);
  }
  free(array);
}

void calculateSumOfEachRow(int **array, int n, int m) {
  for (int i = 0; i < n; i++) {
    int sum = 0;
    for (int j = 0; j < m; j++) {
      int *row = array[i];
      int value = row[j];
      sum = sum + value;
    }
    printf("Sum of row %d: %d\n", i, sum);
  }
}

void findMaxValueIn2DArray(int **array, int n, int m) {
  int max = array[0][0];
  for (int i = 0; i < n; i++) {

    for (int j = 0; j < m; j++) {
      if (array[i][j] > max) {
        max = array[i][j];
      }
    }
  }
  printf("Max element: %d\n", max);
}

// functiuon