#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
        instance.value = rand();
    }
    return instance.instance;
}

void setValue(Singleton* s, int value) {
    s->value = value;
}

int getValue(Singleton* s) {
    return s->value;
}

int main() {
    srand(time(NULL));
    Singleton* s = getInstance();
    setValue(s, 42);
    printf("Singleton value: %d\n", getValue(s));
    return 0;
}