#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000

// Design Pattern: Singleton
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int first_time = 1;
    if (first_time) {
        instance.value = rand() % 1000;
        first_time = 0;
    }
    return &instance;
}

void printRandomValue() {
    Singleton* instance = getInstance();
    printf("Random Value: %d\n", instance->value);
}

int main() {
    srand(time(NULL));
    printRandomValue();
    return 0;
}