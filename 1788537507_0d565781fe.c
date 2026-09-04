#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Factory Method Design Pattern
typedef struct {
    void (*create)(int);
} Creator;

void ConcreteCreator1(int data) {
    printf("Creating instance 1 with data: %d\n", data);
}

void ConcreteCreator2(int data) {
    printf("Creating instance 2 with data: %d\n", data);
}

Creator creators[] = {
    {ConcreteCreator1},
    {ConcreteCreator2}
};

int main() {
    srand(time(NULL));

    Singleton* singletonInstance = getInstance();
    printf("Singleton data: %d\n", singletonInstance->data);

    int choice = rand() % 2;
    creators[choice].create(rand() % 100);

    return 0;
}