#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

// Singleton struct
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

// Get Instance function
Singleton* getInstance(int value) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = value;
    }
    return instance;
}

// Main function
int main() {
    srand(time(0));
    int randomValue = rand() % 100;
    Singleton* singleton = getInstance(randomValue);
    printf("Random Value: %d\n", singleton->value);
    return 0;
}