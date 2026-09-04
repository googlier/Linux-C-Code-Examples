#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
    int instance_count;
    struct Singleton *instance[MAX_INSTANCES];
} Singleton;

Singleton* getInstance(int value) {
    static Singleton *s = NULL;
    if (s == NULL) {
        s = malloc(sizeof(Singleton));
        s->data = value;
        s->instance_count = 1;
        s->instance[0] = s;
    } else {
        s->data = value;
        s->instance_count++;
        s->instance[s->instance_count - 1] = s;
    }
    return s;
}

void displayInstances(Singleton *s) {
    printf("Data: %d\n", s->data);
    printf("Instances: %d\n", s->instance_count);
    for (int i = 0; i < s->instance_count; i++) {
        printf("Instance %d: %p\n", i, s->instance[i]);
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 5; i++) {
        int value = rand() % 100;
        Singleton *instance = getInstance(value);
        displayInstances(instance);
    }

    return 0;
}