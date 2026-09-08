#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

static int instance_count = 0;
static void* singleton_instance = NULL;

void* get_instance() {
    if (instance_count < MAX_INSTANCE) {
        instance_count++;
        singleton_instance = malloc(sizeof(int));
        * (int*)singleton_instance = rand() % 100;
    }
    return singleton_instance;
}

// Strategy Pattern
typedef struct {
    void (*execute)();
} Strategy;

void strategy1() {
    printf("Executing Strategy 1\n");
}

void strategy2() {
    printf("Executing Strategy 2\n");
}

void strategy3() {
    printf("Executing Strategy 3\n");
}

Strategy strategies[] = {strategy1, strategy2, strategy3};

int main() {
    srand(time(NULL));
    void* instance = get_instance();
    printf("Singleton Instance Value: %d\n", *(int*)instance);

    int choice = rand() % 3;
    Strategy selected_strategy = strategies[choice];
    selected_strategy.execute();

    return 0;
}