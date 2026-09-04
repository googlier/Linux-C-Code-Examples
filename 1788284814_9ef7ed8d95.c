#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

// Singleton design pattern
typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % MAX_NUM;
    return &instance;
}

void printValue() {
    Singleton* instance = getInstance();
    printf("Value: %d\n", instance->value);
}

int main() {
    srand(time(0));
    printValue();
    return 0;
}