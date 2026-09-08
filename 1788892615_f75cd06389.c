#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Factory Method Design Pattern
typedef struct {
    void (*create)(void);
} Creator;

void createSingleton() {
    Singleton* instance = getInstance();
    printf("Singleton value: %d\n", instance->value);
}

Creator* getCreator() {
    static Creator creator = {createSingleton};
    return &creator;
}

int main() {
    srand(time(NULL));

    Creator* creator = getCreator();
    creator->create();

    return 0;
}