#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int value;
    struct Singleton *instance[MAX_INSTANCES];
    int count;
} Singleton;

Singleton *get_instance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton *)malloc(sizeof(Singleton));
        instance->count = 0;
        for (int i = 0; i < MAX_INSTANCES; i++) {
            instance->instance[i] = NULL;
        }
    }
    return instance;
}

void set_value(int val) {
    Singleton *s = get_instance();
    if (s->count < MAX_INSTANCES) {
        s->instance[s->count++] = s;
        s->value = val;
    }
}

int get_value() {
    Singleton *s = get_instance();
    return s->value;
}

void free_instance() {
    Singleton *s = get_instance();
    for (int i = 0; i < s->count; i++) {
        free(s->instance[i]);
    }
    free(s);
}

int main() {
    srand(time(NULL));
    set_value(rand() % 100);
    printf("Value: %d\n", get_value());
    free_instance();
    return 0;
}