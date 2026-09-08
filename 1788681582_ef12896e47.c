#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STR_LEN 100

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(const char*);
} Strategy;

void strategyA(const char* str) {
    printf("Executing Strategy A: %s\n", str);
}

void strategyB(const char* str) {
    printf("Executing Strategy B: %s\n", str);
}

void strategyC(const char* str) {
    printf("Executing Strategy C: %s\n", str);
}

// Context
typedef struct Context {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context, const char* str) {
    if (context->strategy) {
        context->strategy->execute(str);
    } else {
        printf("No strategy set\n");
    }
}

int main() {
    Context context;
    Strategy strategies[3] = { {strategyA}, {strategyB}, {strategyC} };

    int choice = rand() % 3;
    setStrategy(&context, strategies + choice);

    char input[MAX_STR_LEN];
    printf("Enter a string: ");
    fgets(input, MAX_STR_LEN, stdin);
    input[strcspn(input, "\n")] = 0; // Remove newline character

    executeStrategy(&context, input);

    return 0;
}