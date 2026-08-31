#include <stdio.h>
#include <stdlib.h>

// Singleton Design Pattern
typedef struct {
    int value;
    void (*increment)();
} Singleton;

Singleton* getInstance();
void incrementValue(Singleton*);

Singleton* instance = NULL;

Singleton* getInstance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = 0;
        instance->increment = incrementValue;
    }
    return instance;
}

void incrementValue(Singleton* self) {
    self->value++;
}

int main() {
    Singleton* mySingleton = getInstance();
    mySingleton->increment(mySingleton);
    mySingleton->increment(mySingleton);
    printf("Value: %d\n", mySingleton->value);
    free(mySingleton);
    return 0;
}