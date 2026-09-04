#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
typedef struct {
    int value;
    int (*get_value)(struct Singleton*);
} Singleton;

Singleton* getInstance() {
    static Singleton instance = {0, 0};
    if (instance.value == 0) {
        instance.value = rand() % 100;
    }
    return &instance;
}

int getValue(Singleton* s) {
    return s->value;
}

// Factory Method Design Pattern
typedef struct {
    int (*create_instance)();
} Factory;

Factory* getFactory() {
    static Factory factory = {0};
    if (factory.create_instance == 0) {
        factory.create_instance = getInstance;
    }
    return &factory;
}

Singleton* createInstance() {
    Factory* f = getFactory();
    return f->create_instance();
}

int main() {
    srand(time(NULL));
    Singleton* singleton = createInstance();
    int random_value = getValue(singleton);
    printf("Random Value: %d\n", random_value);
    return 0;
}