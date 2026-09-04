#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance[MAX_INSTANCES];
    static int instance_count = 0;

    if (instance_count < MAX_INSTANCES) {
        instance[instance_count].data = rand() % 100;
        instance_count++;
    }

    return instance;
}

// Factory Pattern
typedef struct {
    void (*createInstance)();
} Factory;

Factory* getFactory() {
    static Factory factory = {getInstance};
    return &factory;
}

int main() {
    srand(time(NULL));

    Factory* factory = getFactory();
    Singleton* singleton = factory->createInstance();
    printf("Random data from Singleton: %d\n", singleton->data);

    return 0;
}