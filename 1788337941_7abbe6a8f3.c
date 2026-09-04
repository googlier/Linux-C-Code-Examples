#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int instanceCreated;
    int randomNumber;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instanceCreated == 0) {
        instance.randomNumber = rand() % 100;
        instance.instanceCreated = 1;
    }
    return &instance;
}

int main() {
    srand(time(NULL));

    Singleton* singletonInstance = getInstance();
    printf("Random Number: %d\n", singletonInstance->randomNumber);

    return 0;
}