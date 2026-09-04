#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int *instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.value = value;
        instance.instance = &instance;
    }
    return instance.instance;
}

void setValue(Singleton *s, int value) {
    s->value = value;
}

int getValue(Singleton *s) {
    return s->value;
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;
    Singleton *s = getInstance(randomValue);
    setValue(s, randomValue + 10);
    printf("Value: %d\n", getValue(s));
    return 0;
}