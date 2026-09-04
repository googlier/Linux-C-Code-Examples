#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int data;
    int (*add)(struct Singleton*, int);
    int (*get_data)(struct Singleton*);
} Singleton;

Singleton* instance = NULL;

Singleton* get_instance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
        instance->add = (int (*)(struct Singleton*, int))(&add);
        instance->get_data = (int (*)(struct Singleton*))(&get_data);
    }
    return instance;
}

int add(Singleton* s, int value) {
    s->data += value;
    return s->data;
}

int get_data(Singleton* s) {
    return s->data;
}

// Problem: Implement a function that uses the Singleton pattern to keep track of the number of times it has been called
// and return the count each time it is called.

int main() {
    srand(time(NULL));
    int calls = rand() % 10 + 1;
    for (int i = 0; i < calls; i++) {
        Singleton* s = get_instance();
        printf("Call %d: Count = %d\n", i + 1, s->add(s, 1));
    }
    return 0;
}