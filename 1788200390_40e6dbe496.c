#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern implementation
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Factory method design pattern implementation
typedef struct {
    void (*create)(void*);
} Creator;

void createSingleton(void* context) {
    Singleton* instance = getInstance();
    printf("Singleton value: %d\n", instance->value);
}

int main() {
    srand(time(NULL));

    Creator creator;
    creator.create = createSingleton;

    creator.create(NULL);

    return 0;
}