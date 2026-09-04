#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
typedef struct {
    int data[SIZE];
    int count;
    int next;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        for (int i = 0; i < SIZE; i++) {
            instance.data[i] = rand() % 100;
        }
        instance.count = SIZE;
        instance.next = 0;
        initialized = 1;
    }
    return &instance;
}

// Factory Design Pattern
typedef struct {
    Singleton* (*createInstance)();
} Factory;

Factory factory = {
    .createInstance = getInstance
};

int main() {
    srand(time(NULL));
    Singleton* instance = factory.createInstance();
    printf("Random data: ");
    for (int i = 0; i < instance->count; i++) {
        printf("%d ", instance->data[i]);
    }
    printf("\nNext value: %d\n", instance->data[instance->next]);
    return 0;
}