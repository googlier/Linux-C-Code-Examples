#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int (*addOne)(void);
} Singleton;

Singleton* getInstance() {
    static Singleton instance = {0, NULL};
    if (instance.addOne == NULL) {
        instance.addOne = (int(*)())realloc(instance.addOne, sizeof(int));
        instance.value = 0;
        instance.addOne = &incrementValue;
    }
    return &instance;
}

int incrementValue() {
    Singleton* instance = getInstance();
    instance->value++;
    return instance->value;
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;

    Singleton* singleton = getInstance();
    singleton->value = randomValue;

    printf("Initial Value: %d\n", singleton->value);
    printf("Incremented Value: %d\n", singleton->addOne());

    return 0;
}