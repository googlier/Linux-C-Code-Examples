#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
typedef struct {
    int data;
} Singleton;

static Singleton* instance = NULL;
static int instance_count = 0;

Singleton* getSingleton() {
    if (instance_count < MAX_INSTANCES) {
        if (instance == NULL) {
            instance = (Singleton*)malloc(sizeof(Singleton));
            if (instance == NULL) {
                return NULL;
            }
            instance->data = rand() % 100;
            instance_count++;
        }
    }
    return instance;
}

// Factory Design Pattern
typedef struct {
    int (*createInstance)();
} Factory;

Factory* getFactory(int type) {
    static Factory factory = {
        .createInstance = NULL
    };
    if (type == 0) {
        factory.createInstance = getSingleton;
    }
    return &factory;
}

int main() {
    srand(time(NULL));

    Factory* factory = getFactory(0);
    Singleton* singleton = factory->createInstance();

    if (singleton != NULL) {
        printf("Singleton Data: %d\n", singleton->data);
    } else {
        printf("Failed to create Singleton instance\n");
    }

    return 0;
}