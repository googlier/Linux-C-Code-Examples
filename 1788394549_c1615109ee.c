#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* strategy_pattern(int operation, int a, int b) {
    int* result = malloc(sizeof(int));
    switch (operation) {
        case 1:
            *result = a + b;
            break;
        case 2:
            *result = a - b;
            break;
        case 3:
            *result = a * b;
            break;
        case 4:
            *result = b != 0 ? a / b : 0;
            break;
        default:
            *result = 0;
            break;
    }
    return (void*)result;
}

int main() {
    srand(time(0));
    int operation = rand() % 4 + 1;
    int a = rand() % 100;
    int b = rand() % 100;
    void* result = strategy_pattern(operation, a, b);
    printf("Operation: %d, Result: %d\n", operation, *(int*)result);
    free(result);
    return 0;
}