#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Factory Method Design Pattern
typedef struct {
    void (*create)();
} Creator;

void createRandomNumber() {
    printf("Random Number: %d\n", rand() % 100);
}

Creator* getRandomNumberCreator() {
    Creator* creator = (Creator*)malloc(sizeof(Creator));
    creator->create = createRandomNumber;
    return creator;
}

int main() {
    srand(time(NULL));

    Singleton* singletonInstance = getInstance();
    printf("Singleton Value: %d\n", singletonInstance->value);

    Creator* creator = getRandomNumberCreator();
    creator->create();
    free(creator);

    return 0;
}