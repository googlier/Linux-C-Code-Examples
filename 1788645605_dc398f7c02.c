#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void add(int a, int b) {
    printf("%d + %d = %d\n", a, b, a + b);
}

void subtract(int a, int b) {
    printf("%d - %d = %d\n", a, b, a - b);
}

Strategy strategies[] = { {add}, {subtract} };

int main() {
    srand(time(NULL));

    int a = rand() % SIZE;
    int b = rand() % SIZE;

    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);

    int choice = rand() % 2;
    strategies[choice].execute(a, b);

    return 0;
}