#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

// Singleton Design Pattern
typedef struct {
    int data[MAX_SIZE];
    int size;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.size = 0;
    return &instance;
}

void addData(int value) {
    Singleton* instance = getInstance();
    if (instance->size < MAX_SIZE) {
        instance->data[instance->size++] = value;
    } else {
        printf("Singleton instance is full\n");
    }
}

int getData(int index) {
    Singleton* instance = getInstance();
    if (index >= 0 && index < instance->size) {
        return instance->data[index];
    } else {
        printf("Index out of bounds\n");
        return -1;
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 15; i++) {
        addData(rand() % 100);
    }

    for (int i = 0; i < 10; i++) {
        printf("Data at index %d: %d\n", i, getData(i));
    }

    return 0;
}