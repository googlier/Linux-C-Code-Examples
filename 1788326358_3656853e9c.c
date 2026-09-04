#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton instance = {0, NULL};
    if (instance.instance == NULL) {
        instance.value = value;
        instance.instance = &instance;
    }
    return instance.instance;
}

void setValue(Singleton* instance, int value) {
    instance->value = value;
}

int getValue(Singleton* instance) {
    return instance->value;
}

int main() {
    srand(time(NULL));

    Singleton* instance = getInstance(rand() % 100);
    setValue(instance, rand() % 100);
    printf("Value: %d\n", getValue(instance));

    return 0;
}