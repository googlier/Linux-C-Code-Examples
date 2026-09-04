#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Design Pattern
#define SINGLETON_PATTERN
#ifdef SINGLETON_PATTERN
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}
#endif

// Factory Design Pattern
typedef struct {
    void (*create)(void*);
} Factory;

void createInt(void* instance) {
    *(int*)instance = rand() % 100;
}

Factory* getFactory() {
    static Factory factory = {createInt};
    return &factory;
}

int main() {
    #ifdef SINGLETON_PATTERN
    Singleton* singleton = getInstance();
    singleton->data = 42;
    printf("Singleton data: %d\n", singleton->data);
    #endif

    Factory* factory = getFactory();
    int value;
    factory->create(&value);
    printf("Factory value: %d\n", value);

    return 0;
}