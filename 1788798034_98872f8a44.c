#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void printRandomNumber() {
    srand(time(NULL));
    int randomNumber = rand() % 100;
    printf("Random Number: %d\n", randomNumber);
}

int main() {
    printRandomNumber();
    return 0;
}