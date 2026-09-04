#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int (*add)(struct Singleton*, int);
} Singleton;

Singleton* getInstance() {
    static Singleton instance = {0, NULL};
    if (instance.data == 0) {
        instance.add = (int (*)(struct Singleton*, int))(&instance.add);
        instance.data = 10;
    }
    return &instance;
}

int add(Singleton* self, int value) {
    self->data += value;
    return self->data;
}

int main() {
    Singleton* singleton = getInstance();
    printf("Initial value: %d\n", singleton->data);
    int result = singleton->add(singleton, 5);
    printf("After adding 5: %d\n", result);
    return 0;
}