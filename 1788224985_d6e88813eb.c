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

// Factory Design Pattern
typedef struct {
    void (*createInstance)(void);
} Factory;

void createSingletonInstance(void) {
    printf("Singleton instance created with value: %d\n", getInstance()->value);
}

Factory factory = {
    .createInstance = createSingletonInstance
};

int main(void) {
    srand(time(NULL));
    factory.createInstance();
    return 0;
}