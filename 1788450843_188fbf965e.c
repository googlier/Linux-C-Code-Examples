#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton *)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Factory Method Design Pattern
typedef struct Creator {
    void (*create)();
} Creator;

void createRandomNumber() {
    Singleton *singleton = getInstance();
    printf("Random Number: %d\n", singleton->value);
}

Creator *getCreator() {
    Creator *creator = (Creator *)malloc(sizeof(Creator));
    creator->create = createRandomNumber;
    return creator;
}

int main() {
    srand(time(NULL));

    Creator *creator = getCreator();
    creator->create();

    free(creator->create);
    free(creator);

    return 0;
}