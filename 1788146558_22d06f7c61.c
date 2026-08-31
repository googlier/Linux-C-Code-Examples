#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getSingleton() {
    static Singleton instance;
    instance.data = rand() % 1000;
    return &instance;
}

// Factory Design Pattern
typedef struct {
    int (*create)(int);
} Factory;

Factory* getFactory(int type) {
    static Factory factory;
    if (type == 1) {
        factory.create = (int (*)(int))getSingleton;
    } else {
        factory.create = (int (*)(int))malloc(sizeof(int));
    }
    return &factory;
}

int main() {
    srand(time(NULL));
    int choice = rand() % 2 + 1;
    Factory* factory = getFactory(choice);
    void* instance = factory->create(0);

    if (choice == 1) {
        printf("Singleton data: %d\n", ((Singleton*)instance)->data);
    } else {
        printf("Random number: %d\n", *(int*)instance);
        free(instance);
    }

    return 0;
}