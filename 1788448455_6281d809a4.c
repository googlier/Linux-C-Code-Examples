#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int (*add)(struct Singleton*, int);
} Singleton;

Singleton* getSingleton() {
    static Singleton instance = {0, NULL};
    if (instance.add == NULL) {
        instance.add = (int (*)(struct Singleton*, int))realloc(instance.add, sizeof(int (*)(struct Singleton*, int)));
        instance.add[0] = (int (*)(struct Singleton*, int))&addValue;
    }
    return &instance;
}

int addValue(Singleton* self, int value) {
    self->value += value;
    return self->value;
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;
    
    Singleton* singleton = getSingleton();
    int result = singleton->add(singleton, randomValue);
    
    printf("Result: %d\n", result);
    
    return 0;
}