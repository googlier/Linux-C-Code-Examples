#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 10

// Singleton Design Pattern
static int *instance = NULL;

int *get_instance() {
    if (instance == NULL) {
        instance = (int *)malloc(sizeof(int));
        *instance = rand() % MAX;
    }
    return instance;
}

void release_instance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

// Strategy Design Pattern
typedef struct Strategy {
    int (*execute)(int, int);
} Strategy;

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

void execute_strategy(Strategy *strategy, int a, int b) {
    printf("Result: %d\n", strategy->execute(a, b));
}

int main() {
    srand(time(NULL));

    // Create Singleton Instance
    int *singleton_value = get_instance();
    printf("Singleton Value: %d\n", *singleton_value);
    release_instance();

    // Use Strategy Pattern
    Strategy add_strategy = {add};
    Strategy subtract_strategy = {subtract};

    execute_strategy(&add_strategy, 10, 5);
    execute_strategy(&subtract_strategy, 10, 5);

    return 0;
}