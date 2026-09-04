#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int value;
    struct Singleton *instance;
};

struct Singleton* getInstance(int value) {
    static struct Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->value = value;
        instance->instance = instance;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;
    struct Singleton *singleton = getInstance(randomValue);
    printf("Singleton value: %d\n", singleton->value);
    return 0;
}