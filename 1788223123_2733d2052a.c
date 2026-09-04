#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Strategy
// Problem: Implement a function to calculate the nth Fibonacci number using recursion with memoization

#define MAX_N 1000

int fib_cache[MAX_N];

int fibonacci(int n) {
    if (n <= 1) return n;
    if (fib_cache[n] != -1) return fib_cache[n];
    fib_cache[n] = fibonacci(n - 1) + fibonacci(n - 2);
    return fib_cache[n];
}

int main() {
    srand(time(0));
    int n = rand() % MAX_N + 1;
    for (int i = 0; i < MAX_N; i++) {
        fib_cache[i] = -1;
    }
    printf("Fibonacci of %d is %d\n", n, fibonacci(n));
    return 0;
}