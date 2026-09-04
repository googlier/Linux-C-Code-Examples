#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int instances = 0;

    if (instances < MAX_INSTANCES) {
        instances++;
        return &instance;
    } else {
        printf("Singleton instance limit reached\n");
        return NULL;
    }
}

// Factory Design Pattern
typedef struct {
    void (*createInstance)(void);
} Factory;

Factory* getFactory(int type) {
    static Factory factory;
    static int created = 0;

    if (type == 1 && !created) {
        factory.createInstance = getInstance;
        created = 1;
        return &factory;
    } else {
        printf("Factory type not supported\n");
        return NULL;
    }
}

int main() {
    srand(time(NULL));

    int type = rand() % 2 + 1;
    Factory* factory = getFactory(type);

    if (factory) {
        Singleton* instance = factory->createInstance();
        if (instance) {
            instance->data = rand() % 100;
            printf("Singleton data: %d\n", instance->data);
        }
    }

    return 0;
}