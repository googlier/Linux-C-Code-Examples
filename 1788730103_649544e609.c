#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Singleton Pattern Implementation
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
    }
}

int getData(int index) {
    Singleton* instance = getInstance();
    if (index >= 0 && index < instance->count) {
        return instance->data[index];
    }
    return -1;
}

int main() {
    srand(time(0));

    for (int i = 0; i < 10; i++) {
        addData(rand() % 100);
    }

    for (int i = 0; i < 5; i++) {
        printf("Data at index %d: %d\n", i, getData(i));
    }

    return 0;
}