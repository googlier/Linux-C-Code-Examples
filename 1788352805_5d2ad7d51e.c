#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instances[MAX_INSTANCES];
    static int createdCount = 0;
    if (createdCount < MAX_INSTANCES) {
        instances[createdCount].value = rand() % 100;
        instances[createdCount].count = 1;
        createdCount++;
        return &instances[createdCount - 1];
    } else {
        instances[createdCount - 1].count++;
        return &instances[createdCount - 1];
    }
}

// Factory Pattern
typedef struct {
    int (*createInstance)();
} Factory;

Factory factory = {getInstance};

int main() {
    srand(time(0));
    Singleton* singletonInstance1 = factory.createInstance();
    Singleton* singletonInstance2 = factory.createInstance();
    Singleton* singletonInstance3 = factory.createInstance();

    printf("Singleton Instance 1 Value: %d Count: %d\n", singletonInstance1->value, singletonInstance1->count);
    printf("Singleton Instance 2 Value: %d Count: %d\n", singletonInstance2->value, singletonInstance2->count);
    printf("Singleton Instance 3 Value: %d Count: %d\n", singletonInstance3->value, singletonInstance3->count);

    return 0;
}