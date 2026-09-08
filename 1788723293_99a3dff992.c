#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
typedef struct Singleton {
    int *data;
    int size;
    static struct Singleton *instance;
} Singleton;

Singleton *Singleton::instance = NULL;

Singleton* Singleton::getInstance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = (int*)malloc(SIZE * sizeof(int));
        instance->size = SIZE;
        for (int i = 0; i < SIZE; i++) {
            instance->data[i] = rand() % 100;
        }
    }
    return instance;
}

void printData() {
    Singleton *singleton = Singleton::getInstance();
    printf("Data: ");
    for (int i = 0; i < singleton->size; i++) {
        printf("%d ", singleton->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    printData();
    return 0;
}