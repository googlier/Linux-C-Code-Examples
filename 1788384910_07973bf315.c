#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 100

// Singleton Design Pattern
typedef struct Singleton {
    char data[MAX_LENGTH];
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(const char* data) {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
        strcpy(instance.data, data);
    }
    return instance.instance;
}

// Factory Design Pattern
typedef struct Factory {
    Singleton* (*createInstance)(const char*);
} Factory;

Factory* createFactory() {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    factory->createInstance = getInstance;
    return factory;
}

int main() {
    srand(time(NULL));

    Factory* factory = createFactory();
    const char* data = "Random Data";

    Singleton* singleton = factory->createInstance(data);
    printf("Singleton Data: %s\n", singleton->data);

    free(factory);

    return 0;
}