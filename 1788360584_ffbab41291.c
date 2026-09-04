#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instances[MAX_INSTANCES];
    static int count = 0;
    if (count < MAX_INSTANCES) {
        instances[count].value = rand() % 100;
        count++;
    }
    return instances;
}

// Factory Pattern
typedef struct {
    void (*create)(int*);
} Factory;

void createSingleton(int* instance) {
    *instance = (int)getInstance()->value;
}

Factory factory = {
    .create = createSingleton
};

int main() {
    srand(time(NULL));
    int instance;
    factory.create(&instance);
    printf("Singleton Value: %d\n", instance);
    return 0;
}