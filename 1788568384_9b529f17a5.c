#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton

// Singleton Instance
static struct Singleton {
    int value;
    struct Singleton *instance;
} *singleton_instance = NULL;

// Singleton Constructor
struct Singleton* getInstance(int value) {
    if (singleton_instance == NULL) {
        singleton_instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        if (singleton_instance == NULL) {
            return NULL;
        }
        singleton_instance->value = value;
        singleton_instance->instance = singleton_instance;
    }
    return singleton_instance;
}

// Function to set value in Singleton
void setValue(int value) {
    getInstance(value)->value = value;
}

// Function to get value from Singleton
int getValue() {
    if (singleton_instance == NULL) {
        return -1; // Singleton not initialized
    }
    return singleton_instance->value;
}

int main() {
    srand(time(0));
    int random_value = rand() % 100;
    setValue(random_value);
    printf("Random Value: %d\n", getValue());
    return 0;
}