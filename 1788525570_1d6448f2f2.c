#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int value;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* getInstance() {
    if (Singleton::instance == NULL) {
        Singleton::instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        Singleton::instance->value = rand() % 100;
    }
    return Singleton::instance;
}

// Factory Method Design Pattern
typedef struct {
    void (*createInstance)();
} Factory;

void createSingletonInstance() {
    getInstance();
}

Factory factory = {createSingletonInstance};

int main() {
    srand(time(NULL));
    factory.createInstance();
    struct Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);
    return 0;
}