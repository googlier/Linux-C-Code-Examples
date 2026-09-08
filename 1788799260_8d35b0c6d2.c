#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
typedef struct {
    int data;
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.count++;
    instance.data = rand() % 100;
    return &instance;
}

// Factory Design Pattern
typedef struct {
    void (*create)(void);
} Creator;

void createInstance() {
    Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);
}

Creator* createFactory() {
    static Creator factory;
    factory.create = createInstance;
    return &factory;
}

int main() {
    srand(time(0));

    Creator* factory = createFactory();
    factory->create();

    return 0;
}