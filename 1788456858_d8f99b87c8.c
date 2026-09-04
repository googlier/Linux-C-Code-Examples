#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

// Singleton design pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

int getRandomNumber() {
    return rand() % MAX_NUM;
}

int main() {
    srand(time(0));

    Singleton* instance = getInstance();
    instance->value = getRandomNumber();

    printf("Random number: %d\n", instance->value);

    return 0;
}