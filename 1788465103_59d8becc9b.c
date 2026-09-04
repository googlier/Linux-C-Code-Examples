#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define GET_SINGLETON(type) \
    static type *instance = NULL; \
    static type *getInstance() { \
        if (instance == NULL) { \
            instance = (type *)malloc(sizeof(type)); \
        } \
        return instance; \
    }

typedef struct {
    int data;
    GET_SINGLETON(Singleton)
} Singleton;

void setData(Singleton *s, int value) {
    s->data = value;
}

int getData(Singleton *s) {
    return s->data;
}

int main() {
    srand(time(0));
    int randomValue = rand() % 100;

    Singleton *s = getInstance();
    setData(s, randomValue);

    printf("Random Value: %d\n", getData(s));

    free(s);
    return 0;
}