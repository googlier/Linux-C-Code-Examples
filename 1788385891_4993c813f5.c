#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
        instance.value = rand() % MAX_NUM;
    }
    return instance.instance;
}

void displayValue() {
    Singleton* instance = getInstance();
    printf("Random Value: %d\n", instance->value);
}

int main() {
    srand(time(0));
    displayValue();
    return 0;
}