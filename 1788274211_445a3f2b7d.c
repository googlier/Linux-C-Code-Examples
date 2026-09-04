#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int data;
    int (*add)(int, int);
} Singleton;

Singleton* getInstance() {
    static Singleton instance = {0, NULL};
    if (instance.add == NULL) {
        instance.add = (int (*)(int, int))malloc(sizeof(int (*)(int, int)));
        *instance.add = (int (*)(int, int))((int)(&instance.data) + 4);
    }
    return &instance;
}

int add(int a, int b) {
    return a + b;
}

int main() {
    srand(time(NULL));
    int num1 = rand() % 100;
    int num2 = rand() % 100;

    Singleton* singleton = getInstance();
    singleton->data = num1;
    singleton->add = &add;

    printf("Number 1: %d\n", num1);
    printf("Number 2: %d\n", num2);
    printf("Sum: %d\n", singleton->add(num1, num2));

    free(singleton->add);
    return 0;
}