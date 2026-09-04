#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a simple Singleton pattern
typedef struct {
    int data;
    int (*increment)(struct Singleton*);
    int (*decrement)(struct Singleton*);
} Singleton;

Singleton* instance = NULL;

Singleton* getInstance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
        instance->increment = &increment;
        instance->decrement = &decrement;
    }
    return instance;
}

int increment(Singleton* s) {
    s->data++;
    return s->data;
}

int decrement(Singleton* s) {
    s->data--;
    return s->data;
}

int main() {
    Singleton* s = getInstance();
    printf("Initial value: %d\n", s->data);
    printf("After increment: %d\n", s->increment(s));
    printf("After decrement: %d\n", s->decrement(s));
    return 0;
}