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
    static DataHolder instance = {NULL, 0};
    if (instance.data == NULL) {
        instance.data = (int*)malloc(SIZE * sizeof(int));
        for (int i = 0; i < SIZE; i++) {
            instance.data[i] = rand() % 100;
        }
        instance.size = SIZE;
    }
    return &instance;
}

void printData(DataHolder* holder) {
    for (int i = 0; i < holder->size; i++) {
        printf("%d ", holder->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    DataHolder* holder = getInstance();
    printData(holder);
    return 0;
}