#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

int fibonacci(int n) {
    if (n <= 1)
        return n;
    return fibonacci(n-1) + fibonacci(n-2);
}

int main() {
    srand(time(0));
    int n = rand() % MAX + 1;
    printf("Fibonacci number at position %d is %d\n", n, fibonacci(n));
    return 0;
}