#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int (*add)(int, int);
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = 0;
        instance.add = (int (*)(int, int))&add;
        initialized = 1;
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
    int result = singleton->add(num1, num2);

    printf("Random numbers: %d and %d\n", num1, num2);
    printf("Sum: %d\n", result);

    return 0;
}