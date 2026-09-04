#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int firstTime = 1;
    if (firstTime) {
        instance.value = rand() % 100;
        firstTime = 0;
    }
    return &instance;
}

// Factory Method Design Pattern
typedef struct {
    void (*create)() ;
} Creator;

void createSingleton() {
    printf("Singleton value: %d\n", getInstance()->value);
}

Creator* createFactory() {
    static Creator factory;
    factory.create = createSingleton;
    return &factory;
}

int main() {
    srand(time(0));
    Creator* factory = createFactory();
    factory->create();
    return 0;
}