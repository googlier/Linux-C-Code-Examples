#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton {
    int value;
    struct Singleton *instance;
} singleton;

struct Singleton* getInstance() {
    if(singleton.instance == NULL) {
        singleton.instance = &singleton;
        singleton.value = rand() % 100;
    }
    return singleton.instance;
}

void displayValue() {
    struct Singleton* instance = getInstance();
    printf("Value: %d\n", instance->value);
}

int main() {
    srand(time(0));
    displayValue();
    return 0;
}