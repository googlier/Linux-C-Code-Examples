#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
typedef struct {
    int data[SIZE];
    int index;
    int (*pop)(struct Singleton*);
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        for (int i = 0; i < SIZE; i++) {
            instance.data[i] = rand() % 100;
        }
        instance.index = 0;
        instance.pop = pop;
        initialized = 1;
    }
    return &instance;
}

int pop(Singleton* instance) {
    if (instance->index == SIZE) {
        return -1; // Stack is empty
    }
    return instance->data[instance->index++];
}

int main() {
    srand(time(0));
    Singleton* singleton = getInstance();
    int value = singleton->pop(singleton);
    printf("Popped value: %d\n", value);
    return 0;
}