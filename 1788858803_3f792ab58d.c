#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Design Pattern: Singleton
typedef struct {
    int data[ARRAY_SIZE];
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Function to generate random numbers and store in an array
void generateRandomNumbers(int arr[]) {
    srand(time(NULL));
    for(int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = rand() % 100;
    }
}

// Function to print the array
void printArray(int arr[]) {
    for(int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    Singleton* singleton = getInstance();
    generateRandomNumbers(singleton->data);
    printArray(singleton->data);
    return 0;
}