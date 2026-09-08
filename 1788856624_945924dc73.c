#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int (*getValue)();
    void (*setValue)(int);
} Singleton;

Singleton* getInstance() {
    static Singleton instance = {0, NULL, NULL};
    if (instance.getValue == NULL) {
        instance.getValue = (int (*)()) malloc(sizeof(int));
        *instance.getValue = 0;
        instance.setValue = (void (*)(int)) malloc(sizeof(void (*)(int)));
        instance.setValue = (void (*)(int)) (void*) &setSingletonValue;
    }
    return &instance;
}

void setSingletonValue(int val) {
    Singleton* instance = getInstance();
    *instance->getValue = val;
}

int getSingletonValue() {
    Singleton* instance = getInstance();
    return *instance->getValue;
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;
    getInstance()->setValue(randomValue);
    printf("Random Value: %d\n", getInstance()->getValue());
    return 0;
}