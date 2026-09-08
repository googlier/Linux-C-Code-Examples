#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

int fibonacci(int n) {
    if (n <= 1) return n;
    int a = 0, b = 1, c;
    for (int i = 2; i <= n; i++) {
        c = a + b;
        a = b;
        b = c;
    }
    return b;
}

int main() {
    srand(time(0));
    int n = rand() % MAX + 1;
    printf("The %dth Fibonacci number is: %d\n", n, fibonacci(n));
    return 0;
}