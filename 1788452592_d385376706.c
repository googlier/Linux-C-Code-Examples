#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_NUM 100

int* getInstance() {
    static int instance[MAX_NUM];
    static int count = 0;

    if (count < MAX_NUM) {
        instance[count++] = rand() % 100;
        return instance;
    } else {
        printf("Instance limit reached\n");
        exit(1);
    }
}

// Factory Method Design Pattern
typedef struct {
    int (*generateInstance)();
} InstanceGenerator;

InstanceGenerator* createInstanceGenerator() {
    InstanceGenerator* generator = (InstanceGenerator*)malloc(sizeof(InstanceGenerator));
    generator->generateInstance = getInstance;
    return generator;
}

// Usage
int main() {
    srand(time(NULL));
    InstanceGenerator* generator = createInstanceGenerator();

    int* instance1 = generator->generateInstance();
    int* instance2 = generator->generateInstance();

    printf("Instance 1: %d\n", *instance1);
    printf("Instance 2: %d\n", *instance2);

    free(generator);
    return 0;
}