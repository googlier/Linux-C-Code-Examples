#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int fibonacci(int n) {
    if (n <= 1)
        return n;
    int a = 0, b = 1, c;
    for (int i = 2; i <= n; i++) {
        c = a + b;
        a = b;
        b = c;
    }
    return b;
}

int main() {
    srand(time(NULL));
    int n = rand() % 10 + 1;
    printf("Fibonacci number at position %d is: %d\n", n, fibonacci(n));
    return 0;
}