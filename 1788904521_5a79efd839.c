#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int (*add)(int, int);
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = 0;
        instance->add = (int (*)(int, int))add;
    }
    return instance;
}

int add(int a, int b) {
    return a + b;
}

int main() {
    srand(time(0));
    int a = rand() % 100;
    int b = rand() % 100;
    Singleton* singleton = getInstance();
    int result = singleton->add(a, b);
    printf("Result: %d + %d = %d\n", a, b, result);
    return 0;
}