#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SINGLETON_INSTANCE Singleton* getInstance()
#define SINGLETON_CONSTRUCTOR(class, ...) class(__VA_ARGS__) { \
    static class* instance = NULL; \
    if (instance == NULL) { \
        instance = new class(__VA_ARGS__); \
    } \
    return instance; \
}

class Singleton {
public:
    SINGLETON_CONSTRUCTOR(Singleton)
    void doSomething() {
        printf("Singleton instance is doing something\n");
    }
};

int main() {
    srand(time(0));
    int randomNumber = rand() % 10 + 1;

    if (randomNumber % 2 == 0) {
        SINGLETON_INSTANCE->doSomething();
    } else {
        printf("Random number is odd, no action taken\n");
    }

    return 0;
}