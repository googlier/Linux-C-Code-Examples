#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Factory Design Pattern
typedef struct {
    void (*create)(); // Function pointer to create an object
} Factory;

void createSingleton() {
    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);
}

Factory factory = {
    .create = createSingleton
};

int main() {
    srand(time(0));

    factory.create();

    return 0;
}