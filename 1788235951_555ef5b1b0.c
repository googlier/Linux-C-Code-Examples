#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory Pattern
typedef struct {
    void (*create)(int);
} Creator;

void createInstance(int value) {
    Singleton* instance = getInstance();
    instance->value = value;
}

int main() {
    srand(time(NULL));
    int value = rand() % 100;

    Creator* creator = (Creator*)malloc(sizeof(Creator));
    creator->create = createInstance;
    creator->create(value);

    Singleton* instance = getInstance();
    printf("Random value: %d\n", instance->value);

    free(creator);
    return 0;
}