#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int instanceCount;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int created = 0;
    if (!created) {
        instance.instanceCount = 0;
        created = 1;
    }
    return &instance;
}

void incrementInstance() {
    getInstance()->instanceCount++;
}

int getInstanceCount() {
    return getInstance()->instanceCount;
}

int main() {
    srand(time(0));

    int n = rand() % 10 + 1;

    for (int i = 0; i < n; i++) {
        incrementInstance();
    }

    printf("Number of instances: %d\n", getInstanceCount());

    return 0;
}