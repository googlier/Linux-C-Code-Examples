#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int fibonacci(int n) {
    if (n <= 1)
        return n;
    return fibonacci(n-1) + fibonacci(n-2);
}

int main() {
    srand(time(0));
    int n = rand() % 20; // Random number between 0 and 19
    printf("Fibonacci number at position %d is %d\n", n, fibonacci(n));
    return 0;
}