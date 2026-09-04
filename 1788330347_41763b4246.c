#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int number;
} NumberWrapper;

NumberWrapper* createNumberWrapper(int number) {
    NumberWrapper* wrapper = (NumberWrapper*)malloc(sizeof(NumberWrapper));
    wrapper->number = number;
    return wrapper;
}

void destroyNumberWrapper(NumberWrapper* wrapper) {
    free(wrapper);
}

int add(NumberWrapper* wrapper1, NumberWrapper* wrapper2) {
    return wrapper1->number + wrapper2->number;
}

int main() {
    srand(time(NULL));
    NumberWrapper* num1 = createNumberWrapper(rand() % 100);
    NumberWrapper* num2 = createNumberWrapper(rand() % 100);

    printf("Number 1: %d\n", num1->number);
    printf("Number 2: %d\n", num2->number);
    printf("Sum: %d\n", add(num1, num2));

    destroyNumberWrapper(num1);
    destroyNumberWrapper(num2);

    return 0;
}