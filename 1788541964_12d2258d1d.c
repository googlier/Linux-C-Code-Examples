#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
typedef struct {
    int data;
    int (*addOne)(void);
} Singleton;

Singleton* getInstance() {
    static Singleton instance = {0, NULL};
    if (instance.addOne == NULL) {
        instance.addOne = &increment;
    }
    return &instance;
}

int increment() {
    Singleton* instance = getInstance();
    return instance->data++;
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;
    getInstance()->data = randomValue;
    printf("Initial Value: %d\n", getInstance()->data);
    printf("After increment: %d\n", getInstance()->addOne());
    printf("After another increment: %d\n", getInstance()->addOne());
    return 0;
}