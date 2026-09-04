#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void printFibonacci(int count) {
    int first = 0, second = 1, next, i;
    for(i = 0; i < count; i++) {
        printf("%d ", first);
        next = first + second;
        first = second;
        second = next;
    }
    printf("\n");
}

int main() {
    srand(time(0));
    int count = rand() % 10 + 1;
    printf("Fibonacci series of %d numbers: ", count);
    printFibonacci(count);
    return 0;
}