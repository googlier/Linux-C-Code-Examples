#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Design Pattern: Singleton
typedef struct {
    int* data;
} DataHolder;

DataHolder* getInstance() {
    static DataHolder* instance = NULL;
    if (instance == NULL) {
        instance = (DataHolder*)malloc(sizeof(DataHolder));
        instance->data = (int*)malloc(ARRAY_SIZE * sizeof(int));
    }
    return instance;
}

// Function to populate array with random values
void populateArray() {
    DataHolder* holder = getInstance();
    srand(time(NULL));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        holder->data[i] = rand() % 100;
    }
}

// Function to print array
void printArray() {
    DataHolder* holder = getInstance();
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", holder->data[i]);
    }
    printf("\n");
}

int main() {
    populateArray();
    printArray();
    return 0;
}