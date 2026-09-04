#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
typedef struct {
    int *data;
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.data == NULL) {
        instance.data = (int *)malloc(SIZE * sizeof(int));
        instance.count = 0;
    }
    return &instance;
}

void addData(int value) {
    Singleton *singleton = getInstance();
    if (singleton->count < SIZE) {
        singleton->data[singleton->count++] = value;
    } else {
        printf("Data array is full\n");
    }
}

void printData() {
    Singleton *singleton = getInstance();
    for (int i = 0; i < singleton->count; i++) {
        printf("%d ", singleton->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 15; i++) {
        addData(rand() % 100);
    }

    printData();

    return 0;
}