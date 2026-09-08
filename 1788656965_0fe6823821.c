#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int (*getValue)(void);
} Singleton;

Singleton* getInstance(int initial_value) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = initial_value;
        instance->getValue = getValue;
    }
    return instance;
}

int getValue(void) {
    static Singleton* instance = getInstance(0);
    return instance->data;
}

void setValue(int value) {
    static Singleton* instance = getInstance(0);
    instance->data = value;
}

int main() {
    srand(time(NULL));
    setValue(rand() % 100);
    printf("Value: %d\n", getValue());
    return 0;
}