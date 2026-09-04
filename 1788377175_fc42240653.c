#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100; // Initialize data with a random number
    }
    return instance;
}

// Factory Method Pattern Implementation
typedef struct {
    void (*create)(int);
} Creator;

void createSingleton(int data) {
    Singleton* singleton = getInstance();
    singleton->data = data;
}

void createFactoryMethod(Creator* creator, int data) {
    creator->create(data);
}

int main() {
    srand(time(0));
    Creator* creator = (Creator*)malloc(sizeof(Creator));
    creator->create = createSingleton;

    createFactoryMethod(creator, 42);

    Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    free(creator);
    return 0;
}