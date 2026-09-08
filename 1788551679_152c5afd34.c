#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

// SingletonInstance
static struct Singleton* SingletonInstance = NULL;

// Singleton structure
struct Singleton {
    int value;
};

// GetInstance function
struct Singleton* GetInstance() {
    if (SingletonInstance == NULL) {
        SingletonInstance = (struct Singleton*)malloc(sizeof(struct Singleton));
        if (SingletonInstance == NULL) {
            return NULL;
        }
        SingletonInstance->value = rand();
    }
    return SingletonInstance;
}

// SetRandomValue function
void SetRandomValue(struct Singleton* instance) {
    instance->value = rand();
}

// Main function
int main() {
    srand(time(NULL));
    struct Singleton* instance = GetInstance();
    printf("Initial Value: %d\n", instance->value);
    SetRandomValue(instance);
    printf("New Value: %d\n", instance->value);
    return 0;
}