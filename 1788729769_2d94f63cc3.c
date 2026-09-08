#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
    int (*read)(void);
    void (*write)(int);
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = 0;
        instance.read = [](void) { return instance.value; };
        instance.write = [](int v) { instance.value = v; };
        initialized = 1;
    }
    return &instance;
}

// Factory Pattern
typedef struct {
    void (*create)(void);
    void (*destroy)(void);
} Factory;

void createInstance(void) {
    Singleton* instance = getInstance();
    printf("Instance created with value: %d\n", instance->read());
}

void destroyInstance(void) {
    Singleton* instance = getInstance();
    printf("Instance destroyed\n");
}

// Usage
int main(void) {
    srand(time(NULL));
    Factory factory = {createInstance, destroyInstance};
    factory.create();
    getInstance()->write(rand() % 100);
    factory.destroy();
    return 0;
}