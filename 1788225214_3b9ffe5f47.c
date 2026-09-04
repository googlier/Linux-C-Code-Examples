#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define INSTANCE_MAX 10

typedef struct {
    int data[INSTANCE_MAX];
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

void set(int value) {
    Singleton* instance = getInstance();
    if (instance->count < INSTANCE_MAX) {
        instance->data[instance->count++] = value;
    }
}

int get(int index) {
    Singleton* instance = getInstance();
    if (index >= 0 && index < instance->count) {
        return instance->data[index];
    }
    return -1;
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 15; i++) {
        set(rand() % 100);
    }
    for (int i = 0; i < 10; i++) {
        printf("get(%d) = %d\n", i, get(i));
    }
    return 0;
}