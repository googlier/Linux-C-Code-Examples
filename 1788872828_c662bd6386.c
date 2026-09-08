#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void printRandomNumber(int lower, int upper) {
    int num = (rand() % (upper - lower + 1)) + lower;
    printf("Random number between %d and %d is: %d\n", lower, upper, num);
}

int main() {
    srand(time(0));
    printRandomNumber(1, 100);
    return 0;
}