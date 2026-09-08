#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int fibonacci(int n) {
    if (n <= 1)
        return n;
    else
        return fibonacci(n-1) + fibonacci(n-2);
}

int main() {
    srand(time(NULL));
    int n = rand() % 10 + 1;
    printf("Fibonacci number at position %d is: %d\n", n, fibonacci(n));
    return 0;
}