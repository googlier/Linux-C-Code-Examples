#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int value;
    int (*apply)(int);
} Decorator;

int increment(int num) {
    return num + 1;
}

int decrement(int num) {
    return num - 1;
}

int doubleNum(int num) {
    return num * 2;
}

Decorator createDecorator(int (*func)(int)) {
    Decorator decorator = {0, func};
    return decorator;
}

int applyDecorator(Decorator decorator, int num) {
    return decorator.apply(num);
}

int main() {
    srand(time(0));
    int num = rand() % MAX_NUM;
    int choice = rand() % 3;

    Decorator decorator;
    if (choice == 0) {
        decorator = createDecorator(increment);
    } else if (choice == 1) {
        decorator = createDecorator(decrement);
    } else {
        decorator = createDecorator(doubleNum);
    }

    int result = applyDecorator(decorator, num);
    printf("Original number: %d\n", num);
    printf("Modified number: %d\n", result);

    return 0;
}