#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

// Singleton Design Pattern
typedef struct {
    int* data;
    int count;
} DataHolder;

DataHolder* getInstance() {
    static DataHolder instance;
    if (instance.data == NULL) {
        instance.data = (int*)malloc(SIZE * sizeof(int));
        instance.count = 0;
        srand(time(NULL));
        for (int i = 0; i < SIZE; i++) {
            instance.data[i] = rand() % 100;
        }
    }
    return &instance;
}

void printData() {
    DataHolder* instance = getInstance();
    for (int i = 0; i < instance->count; i++) {
        printf("%d ", instance->data[i]);
    }
    printf("\n");
}

int main() {
    printData();
    return 0;
}