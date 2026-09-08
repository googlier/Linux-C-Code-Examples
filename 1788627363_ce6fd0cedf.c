#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = value;
    }
    return instance;
}

// Factory Method Pattern
typedef struct {
    void (*createInstance)();
} Creator;

void createInstanceImpl() {
    printf("Creating instance\n");
}

Creator creator = { createInstanceImpl };

// Observer Pattern
typedef struct {
    void (*update)();
} Observer;

void updateImpl() {
    printf("Observer updated\n");
}

Observer observer = { updateImpl };

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* singleton = getInstance(42);
    printf("Singleton data: %d\n", singleton->data);

    // Factory Method Pattern Usage
    Creator* creatorInstance = &creator;
    creatorInstance->createInstance();

    // Observer Pattern Usage
    Observer* observerInstance = &observer;
    observerInstance->update();

    return 0;
}