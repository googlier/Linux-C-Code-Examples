#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

// Strategy Pattern
typedef struct Strategy {
    int (*execute)(int);
} Strategy;

int addOne(int num) {
    return num + 1;
}

int subtractOne(int num) {
    return num - 1;
}

Strategy strategies[] = { {addOne}, {subtractOne} };
int strategy_count = sizeof(strategies) / sizeof(strategies[0]);

int main() {
    srand(time(NULL));
    int num = rand() % MAX_NUM;
    int choice = rand() % strategy_count;
    int result = strategies[choice].execute(num);
    printf("Number: %d, Strategy: %d, Result: %d\n", num, choice, result);
    return 0;
}