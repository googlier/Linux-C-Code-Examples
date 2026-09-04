#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
static struct Singleton {
    int value;
    struct Singleton *instance;
} *singletonInstance = NULL;

struct Singleton* getInstance(int value) {
    if(singletonInstance == NULL) {
        singletonInstance = (struct Singleton*)malloc(sizeof(struct Singleton));
        singletonInstance->value = value;
        singletonInstance->instance = singletonInstance;
    }
    return singletonInstance;
}

void setValue(int value) {
    getInstance(value)->value = value;
}

int getValue() {
    return getInstance(0)->value;
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;
    setValue(randomValue);
    printf("Random Value: %d\n", getValue());
    return 0;
}