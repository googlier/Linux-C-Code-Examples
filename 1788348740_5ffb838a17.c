#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Singleton Design Pattern
typedef struct {
    int data[MAX];
    int count;
    int (*getRandom)(struct Singleton*);
} Singleton;

Singleton* getInstance() {
    static Singleton instance = { .count = 0 };
    static int initialized = 0;
    if (!initialized) {
        srand(time(0));
        for (int i = 0; i < MAX; i++) {
            instance.data[i] = rand();
        }
        initialized = 1;
    }
    return &instance;
}

int getRandom(Singleton* instance) {
    if (instance->count < MAX) {
        return instance->data[instance->count++];
    }
    return -1;
}

int main() {
    Singleton* singleton = getInstance();
    int randomValue = getRandom(singleton);
    if (randomValue != -1) {
        printf("Random value: %d\n", randomValue);
    } else {
        printf("No more random values available.\n");
    }
    return 0;
}