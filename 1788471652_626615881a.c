#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern implementation in C

#define MAX_INSTANCES 5

typedef struct Singleton {
    int value;
    struct Singleton *instance[MAX_INSTANCES];
} Singleton;

Singleton *Singleton_getInstance() {
    static Singleton instances[MAX_INSTANCES] = {0};
    static int count = 0;

    if (count >= MAX_INSTANCES) {
        printf("Maximum instances reached\n");
        return NULL;
    }

    return &instances[count++];
}

void Singleton_setValue(Singleton *singleton, int value) {
    singleton->value = value;
}

int Singleton_getValue(Singleton *singleton) {
    return singleton->value;
}

int main() {
    srand(time(NULL));

    Singleton *singleton1 = Singleton_getInstance();
    Singleton_setValue(singleton1, 42);

    Singleton *singleton2 = Singleton_getInstance();
    Singleton_setValue(singleton2, 17);

    if (singleton1 == singleton2) {
        printf("Singleton pattern works correctly\n");
    } else {
        printf("Singleton pattern failed\n");
    }

    printf("Value from singleton1: %d\n", Singleton_getValue(singleton1));
    printf("Value from singleton2: %d\n", Singleton_getValue(singleton2));

    return 0;
}