#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1
typedef struct {
    int value;
} Singleton;

Singleton* getInstance(int initialValue) {
    static Singleton instance[MAX_INSTANCES];
    static int count = 0;
    if (count < MAX_INSTANCES && instance[count].value == 0) {
        instance[count].value = initialValue;
        count++;
    }
    return instance;
}

// Strategy Pattern
typedef struct {
    int (*execute)(int, int);
} Strategy;

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

Strategy getStrategy(char operation) {
    if (operation == '+') {
        return (Strategy){.execute = add};
    } else if (operation == '-') {
        return (Strategy){.execute = subtract};
    } else {
        exit(1);
    }
}

int main() {
    srand(time(0));
    int randomValue = rand() % 100;
    Singleton* singleton = getInstance(randomValue);
    printf("Singleton Value: %d\n", singleton->value);

    char operation = rand() % 2 ? '+' : '-';
    Strategy strategy = getStrategy(operation);
    int result = strategy.execute(10, 5);
    printf("Operation: %c Result: %d\n", operation, result);

    return 0;
}