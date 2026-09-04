#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(0));
    int choice = rand() % 3;
    int num = rand() % 100;
    int result;

    switch (choice) {
        case 0:
            result = num * 2;
            break;
        case 1:
            result = num + 5;
            break;
        case 2:
            result = num / 2;
            break;
    }

    printf("Random number: %d\n", num);
    printf("Result: %d\n", result);

    return 0;
}