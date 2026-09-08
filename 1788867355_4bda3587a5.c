#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

int main() {
    srand(time(NULL));

    // Generate random value
    int randomValue = rand() % 100;

    // Use Singleton pattern to store the random value
    Singleton* instance = getInstance();
    instance->value = randomValue;

    // Print the stored value
    printf("Random Value: %d\n", instance->value);

    return 0;
}