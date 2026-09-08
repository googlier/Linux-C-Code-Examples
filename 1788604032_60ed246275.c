#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Factory Design Pattern
typedef struct {
    void (*create)(void*);
} Factory;

void createSingleton(void* obj) {
    Singleton* singleton = (Singleton*)obj;
    singleton->data = rand() % 100;
}

Factory factory = {createSingleton};

int main() {
    srand(time(NULL));
    Singleton* singleton1 = getInstance();
    printf("Singleton Data: %d\n", singleton1->data);

    Factory* factoryInstance = &factory;
    Singleton* singleton2 = getInstance();
    printf("Singleton Data: %d\n", singleton2->data);

    if (singleton1 == singleton2) {
        printf("Singletons are the same instance\n");
    } else {
        printf("Singletons are different instances\n");
    }

    factoryInstance->create(singleton2);
    printf("Singleton Data After Factory Creation: %d\n", singleton2->data);

    return 0;
}