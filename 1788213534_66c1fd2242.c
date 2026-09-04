#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int (*get_data)(void);
    void (*set_data)(int);
} Singleton;

Singleton* get_singleton_instance() {
    static Singleton instance = {0, NULL, NULL};
    if (instance.get_data == NULL) {
        instance.get_data = &instance.data;
        instance.set_data = (void (*)(int))(&instance.data);
    }
    return &instance;
}

// Problem: Implement a function to find the nth Fibonacci number using the Singleton pattern.

int fibonacci(int n) {
    if (n <= 1) return n;
    Singleton *singleton = get_singleton_instance();
    int a = 0, b = 1, c;
    for (int i = 2; i <= n; i++) {
        c = *singleton->get_data();
        *singleton->set_data(a + b);
        a = b;
        b = c;
    }
    return *singleton->get_data();
}

int main() {
    srand(time(0));
    int n = rand() % 20 + 1; // Generate a random number between 1 and 20
    printf("Fibonacci(%d) = %d\n", n, fibonacci(n));
    return 0;
}