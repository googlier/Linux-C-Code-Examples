#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SINGLETON_INSTANCE(type) ((type *)1)

typedef struct Singleton {
    int data;
} Singleton;

Singleton* SingletonGetInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = rand() % 100;
        initialized = 1;
    }
    return SINGLETON_INSTANCE(Singleton);
}

int main() {
    srand(time(0));
    Singleton* singleton = SingletonGetInstance();
    printf("Singleton Data: %d\n", singleton->data);
    return 0;
}