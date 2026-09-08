#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
#define MAX_NUMBERS 100

typedef struct {
    int numbers[MAX_NUMBERS];
    int count;
} NumberHolder;

NumberHolder* getNumberHolder() {
    static NumberHolder nh;
    if (nh.count == 0) {
        srand(time(NULL));
        for (int i = 0; i < MAX_NUMBERS; i++) {
            nh.numbers[i] = rand() % 1000;
        }
        nh.count = MAX_NUMBERS;
    }
    return &nh;
}

int main() {
    NumberHolder* nh = getNumberHolder();
    for (int i = 0; i < 10; i++) {
        printf("%d\n", nh->numbers[rand() % nh->count]);
    }
    return 0;
}