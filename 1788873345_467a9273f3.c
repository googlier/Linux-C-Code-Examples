#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton design pattern
typedef struct {
    int data[ARRAY_SIZE];
    int count;
    int nextIndex;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->count = 0;
        instance->nextIndex = 0;
    }
    return instance;
}

void addData(int value) {
    Singleton* instance = getInstance();
    if (instance->count < ARRAY_SIZE) {
        instance->data[instance->nextIndex++] = value;
        instance->count++;
    } else {
        printf("Array is full\n");
    }
}

void printData() {
    Singleton* instance = getInstance();
    for (int i = 0; i < instance->count; i++) {
        printf("%d ", instance->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 150; i++) {
        addData(rand() % 100);
    }
    printData();
    return 0;
}