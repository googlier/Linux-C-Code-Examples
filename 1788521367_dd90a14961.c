#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int (*add)(int, int);
} Singleton;

Singleton* getInstance() {
    static Singleton instance = {0, NULL};
    if (instance.add == NULL) {
        instance.add = (int (*)(int, int))malloc(sizeof(int (*)(int, int)));
        *instance.add = (int (*)(int, int))(void*)((long)add);
    }
    return &instance;
}

int add(int a, int b) {
    return a + b;
}

int main() {
    srand(time(0));
    int a = rand() % 100;
    int b = rand() % 100;
    Singleton* singleton = getInstance();
    singleton->value = (*singleton->add)(a, b);
    printf("Result: %d\n", singleton->value);
    return 0;
}