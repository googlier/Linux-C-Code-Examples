#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int(*add)(struct Singleton*, int);
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;

    if (!initialized) {
        instance.data = 0;
        instance.add = &add;
        initialized = 1;
    }

    return &instance;
}

int add(Singleton* self, int value) {
    self->data += value;
    return self->data;
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    int randomValue = rand() % 100;

    printf("Initial data: %d\n", singleton->data);
    printf("Adding %d to data\n", randomValue);
    int result = singleton->add(singleton, randomValue);
    printf("Updated data: %d\n", result);

    return 0;
}