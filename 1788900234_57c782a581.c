#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
typedef struct {
    int *data;
    int size;
} DataHolder;

DataHolder *getInstance() {
    static DataHolder instance = {NULL, 0};
    if (instance.data == NULL) {
        instance.data = (int *)malloc(ARRAY_SIZE * sizeof(int));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance.data[i] = rand() % 100;
        }
        instance.size = ARRAY_SIZE;
    }
    return &instance;
}

void printData() {
    DataHolder *holder = getInstance();
    for (int i = 0; i < holder->size; i++) {
        printf("%d ", holder->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    printData();
    return 0;
}