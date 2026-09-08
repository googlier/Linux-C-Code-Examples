#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
typedef struct {
    int* data;
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.data == NULL) {
        instance.data = (int*)malloc(SIZE * sizeof(int));
        instance.count = 0;
    }
    return &instance;
}

void addValue(int value) {
    Singleton* instance = getInstance();
    if (instance->count < SIZE) {
        instance->data[instance->count++] = value;
    } else {
        printf("Buffer Overflow\n");
    }
}

void printValues() {
    Singleton* instance = getInstance();
    for (int i = 0; i < instance->count; i++) {
        printf("%d ", instance->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    for (int i = 0; i < 15; i++) {
        addValue(rand() % 100);
    }
    printValues();
    return 0;
}