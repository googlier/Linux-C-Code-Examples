#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Singleton Design Pattern
typedef struct {
    int data[MAX];
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.count = 0;
    return &instance;
}

void addData(int value) {
    Singleton* instance = getInstance();
    if (instance->count < MAX) {
        instance->data[instance->count++] = value;
    } else {
        printf("Cannot add more data, array is full\n");
    }
}

int getData(int index) {
    Singleton* instance = getInstance();
    if (index >= 0 && index < instance->count) {
        return instance->data[index];
    } else {
        printf("Invalid index\n");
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