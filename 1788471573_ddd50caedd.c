#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
typedef struct {
    int *data;
    int count;
} DataSingleton;

DataSingleton* getInstance() {
    static DataSingleton instance = {NULL, 0};
    if (instance.data == NULL) {
        instance.data = (int*)malloc(SIZE * sizeof(int));
        for (int i = 0; i < SIZE; i++) {
            instance.data[i] = rand() % 100;
        }
        instance.count = SIZE;
    }
    return &instance;
}

void printData(DataSingleton *instance) {
    for (int i = 0; i < instance->count; i++) {
        printf("%d ", instance->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    DataSingleton *instance = getInstance();
    printData(instance);
    free(instance->data);
    return 0;
}