#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;

    if (!initialized) {
        instance.data = rand() % 100;
        initialized = 1;
    }

    return &instance;
}

int main() {
    srand(time(NULL));

    Singleton* singleton1 = getInstance();
    Singleton* singleton2 = getInstance();

    printf("Data in singleton1: %d\n", singleton1->data);
    printf("Data in singleton2: %d\n", singleton2->data);

    return 0;
}