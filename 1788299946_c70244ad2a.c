#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
typedef struct {
    int value;
    int (*add)(struct Singleton*, int);
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = 0;
        instance.add = (int (*)(struct Singleton*, int))add;
        initialized = 1;
    }
    return &instance;
}

int add(Singleton* self, int num) {
    self->value += num;
    return self->value;
}

int main() {
    srand(time(0));
    int randomNum = rand() % 100;
    Singleton* singleton = getInstance();
    printf("Initial Value: %d\n", singleton->value);
    int result = singleton->add(singleton, randomNum);
    printf("After Adding %d, Value: %d\n", randomNum, result);
    return 0;
}