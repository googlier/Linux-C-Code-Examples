#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int (*getValue)(void);
} Singleton;

Singleton* getInstance() {
    static Singleton instance = {0, NULL};
    if (instance.getValue == NULL) {
        instance.getValue = &getValue;
    }
    return &instance;
}

int getValue() {
    return getInstance()->data;
}

void setValue(int value) {
    getInstance()->data = value;
}

int main() {
    srand(time(0));
    int randomValue = rand() % 100;
    setValue(randomValue);
    printf("Random Value: %d\n", getValue());
    return 0;
}