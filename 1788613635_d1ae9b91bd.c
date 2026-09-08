#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

void useSingleton() {
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);
}

int main() {
    srand(time(NULL));
    useSingleton();
    return 0;
}