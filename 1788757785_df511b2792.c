#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct {
    int data[MAX_OBJECTS];
    int count;
    int index;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.count == 0) {
        srand(time(0));
        for (int i = 0; i < MAX_OBJECTS; i++) {
            instance.data[i] = rand() % 100;
        }
        instance.count = MAX_OBJECTS;
        instance.index = 0;
    }
    return &instance;
}

int getNextNumber() {
    Singleton* instance = getInstance();
    int number = instance->data[instance->index];
    instance->index = (instance->index + 1) % instance->count;
    return number;
}

int main() {
    for (int i = 0; i < 5; i++) {
        printf("%d\n", getNextNumber());
    }
    return 0;
}