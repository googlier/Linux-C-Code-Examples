#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STR_LEN 100

// Singleton Design Pattern
typedef struct {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
    }
    return instance.instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(char*);
} Strategy;

void strategyA(char* str) {
    printf("Executing Strategy A: %s\n", str);
}

void strategyB(char* str) {
    printf("Executing Strategy B: %s\n", str);
}

Strategy strategies[] = {strategyA, strategyB};
int strategyCount = sizeof(strategies) / sizeof(strategies[0]);

int main() {
    Singleton* singleton = getInstance();
    singleton->value = 42;

    char input[MAX_STR_LEN];
    printf("Enter a string: ");
    fgets(input, MAX_STR_LEN, stdin);
    input[strcspn(input, "\n")] = 0;

    int choice;
    printf("Choose a strategy (0 for A, 1 for B): ");
    scanf("%d", &choice);

    if (choice >= 0 && choice < strategyCount) {
        strategies[choice](input);
    } else {
        printf("Invalid choice\n");
    }

    return 0;
}