#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy pattern interface
typedef struct {
    void (*execute)(int);
} Strategy;

// Concrete strategy 1: Reverse the number
void reverseNumber(int num) {
    int reversed = 0;
    while (num != 0) {
        reversed = reversed * 10 + num % 10;
        num /= 10;
    }
    printf("Reversed number: %d\n", reversed);
}

// Concrete strategy 2: Square the number
void squareNumber(int num) {
    printf("Square of number: %d\n", num * num);
}

// Context that uses a strategy
typedef struct {
    Strategy* strategy;
} Context;

// Set strategy in context
void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

// Execute the strategy
void executeStrategy(Context* context, int num) {
    context->strategy->execute(num);
}

int main() {
    srand(time(0));
    Context context;
    Strategy strategies[2] = {{reverseNumber}, {squareNumber}};
    int num = rand() % 100;

    int choice = rand() % 2;
    setStrategy(&context, &strategies[choice]);
    executeStrategy(&context, num);

    return 0;
}