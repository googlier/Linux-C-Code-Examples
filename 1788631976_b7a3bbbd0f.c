#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int (*add)(struct Singleton *, int);
    int (*subtract)(struct Singleton *, int);
} Singleton;

Singleton* getInstance() {
    static Singleton instance = {0, NULL, NULL};
    if (instance.data == 0) {
        instance.add = (int (*)(struct Singleton *, int))realloc(instance.data, sizeof(int) * 2);
        instance.subtract = (int (*)(struct Singleton *, int))realloc(instance.data, sizeof(int) * 2);
        instance.data = 0;
    }
    return &instance;
}

int add(Singleton *self, int value) {
    self->data += value;
    return self->data;
}

int subtract(Singleton *self, int value) {
    self->data -= value;
    return self->data;
}

int main() {
    Singleton *instance = getInstance();
    instance->add = add;
    instance->subtract = subtract;

    printf("Initial value: %d\n", instance->data);
    printf("Add 5: %d\n", instance->add(instance, 5));
    printf("Subtract 3: %d\n", instance->subtract(instance, 3));

    return 0;
}