#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = rand() % 100;
        instance.instance = &instance;
        initialized = 1;
    }
    return instance.instance;
}

void setData(Singleton *s, int data) {
    s->data = data;
}

int getData(Singleton *s) {
    return s->data;
}

int main() {
    srand(time(0));
    Singleton *s = getInstance();
    printf("Initial data: %d\n", getData(s));
    setData(s, 42);
    printf("Updated data: %d\n", getData(s));
    return 0;
}