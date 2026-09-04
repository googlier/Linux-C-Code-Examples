#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;

    if (!initialized) {
        instance.value = rand() % 100;
        initialized = 1;
    }

    return &instance;
}

// Strategy Design Pattern
typedef void (*Strategy)(int);

void strategyA(int num) {
    printf("Strategy A: %d * 2 = %d\n", num, num * 2);
}

void strategyB(int num) {
    printf("Strategy B: %d + 5 = %d\n", num, num + 5);
}

Strategy getStrategy(char choice) {
    switch (choice) {
        case 'A':
            return strategyA;
        case 'B':
            return strategyB;
        default:
            return NULL;
    }
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    char choice;
    printf("Choose strategy (A/B): ");
    scanf(" %c", &choice);

    Strategy strategy = getStrategy(choice);
    if (strategy) {
        strategy(singleton->value);
    } else {
        printf("Invalid choice\n");
    }

    return 0;
}