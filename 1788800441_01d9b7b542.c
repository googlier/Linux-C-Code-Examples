#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Pattern Implementation
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Factory Pattern Implementation
typedef struct {
    int (*create)();
} Factory;

Factory factory = { getInstance };

int createInstance() {
    return factory.create()->value;
}

int main() {
    srand(time(NULL));
    int randomValue = createInstance();
    printf("Random Value: %d\n", randomValue);
    return 0;
}