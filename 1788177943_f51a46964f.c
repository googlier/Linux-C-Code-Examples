#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
typedef struct {
    int* data;
    int size;
} DataHolder;

DataHolder* getInstance() {
    static DataHolder instance;
    if (instance.data == NULL) {
        instance.data = (int*)malloc(SIZE * sizeof(int));
        srand(time(NULL));
        for (int i = 0; i < SIZE; i++) {
            instance.data[i] = rand() % 100;
        }
        instance.size = SIZE;
    }
    return &instance;
}

void printData() {
    DataHolder* holder = getInstance();
    printf("Data: ");
    for (int i = 0; i < holder->size; i++) {
        printf("%d ", holder->data[i]);
    }
    printf("\n");
}

int main() {
    printData();
    return 0;
}