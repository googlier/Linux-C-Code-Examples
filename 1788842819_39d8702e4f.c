#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int (*generateValue)(int);
} Singleton;

Singleton* getInstance() {
    static Singleton instance = {0, NULL};
    if (instance.generateValue == NULL) {
        instance.generateValue = &generateRandomValue;
    }
    return &instance;
}

int generateRandomValue(int max) {
    return rand() % max;
}

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    singleton->value = singleton->generateValue(100);
    printf("Random value: %d\n", singleton->value);
    return 0;
}