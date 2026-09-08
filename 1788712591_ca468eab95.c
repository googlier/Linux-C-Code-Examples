#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX 100

typedef struct {
    int data[MAX];
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.count = 0;
        srand(time(NULL));
        initialized = 1;
    }
    return &instance;
}

void insert(int value) {
    Singleton* instance = getInstance();
    if (instance->count < MAX) {
        instance->data[instance->count++] = value;
    }
}

int removeRandom() {
    Singleton* instance = getInstance();
    if (instance->count > 0) {
        int index = rand() % instance->count;
        int value = instance->data[index];
        instance->data[index] = instance->data[--instance->count];
        return value;
    }
    return -1;
}

int main() {
    insert(10);
    insert(20);
    insert(30);
    printf("Random value removed: %d\n", removeRandom());
    printf("Random value removed: %d\n", removeRandom());
    return 0;
}