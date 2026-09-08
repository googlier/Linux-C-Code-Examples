#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

#define MAX_NUM 100

typedef struct {
    int number;
} NumberHolder;

NumberHolder* getInstance() {
    static NumberHolder instance;
    return &instance;
}

void setNumber(NumberHolder* nh, int num) {
    nh->number = num;
}

int getNumber(NumberHolder* nh) {
    return nh->number;
}

// Program: Generate a random number between 1 and MAX_NUM and store it in a singleton instance

int main() {
    srand(time(NULL));
    int randomNum = rand() % MAX_NUM + 1;
    NumberHolder* nh = getInstance();
    setNumber(nh, randomNum);
    printf("Random Number: %d\n", getNumber(nh));
    return 0;
}