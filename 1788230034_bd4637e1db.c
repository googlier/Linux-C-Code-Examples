#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define INSTANCE_SIZE 100

typedef struct Singleton {
    int data[INSTANCE_SIZE];
    int count;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance = { .count = 0, .instance = NULL };
    if (instance.instance == NULL) {
        instance.instance = &instance;
    }
    return instance.instance;
}

void addData(int value) {
    Singleton *singleton = getInstance();
    if (singleton->count < INSTANCE_SIZE) {
        singleton->data[singleton->count++] = value;
    }
}

int getData(int index) {
    Singleton *singleton = getInstance();
    if (index >= 0 && index < singleton->count) {
        return singleton->data[index];
    }
    return -1;
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 5; i++) {
        addData(rand() % 100);
    }

    for (int i = 0; i < 5; i++) {
        printf("Data at index %d: %d\n", i, getData(i));
    }

    return 0;
}