#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

int main() {
    srand(time(0));
    int num1 = rand() % MAX_NUM + 1;
    int num2 = rand() % MAX_NUM + 1;

    printf("Number 1: %d\n", num1);
    printf("Number 2: %d\n", num2);

    if (num1 > num2) {
        printf("Number 1 is greater than Number 2\n");
    } else if (num1 < num2) {
        printf("Number 2 is greater than Number 1\n");
    } else {
        printf("Number 1 and Number 2 are equal\n");
    }

    return 0;
}