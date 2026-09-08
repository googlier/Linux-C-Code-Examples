#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100

// Strategy Pattern
typedef struct {
    void (*execute)(char*);
} Strategy;

void strategyA(char* data) {
    printf("Strategy A executed with data: %s\n", data);
}

void strategyB(char* data) {
    printf("Strategy B executed with data: %s\n", data);
}

void strategyC(char* data) {
    printf("Strategy C executed with data: %s\n", data);
}

Strategy strategies[] = {strategyA, strategyB, strategyC};
int strategy_count = sizeof(strategies) / sizeof(strategies[0]);

int main() {
    char data[MAX_LEN];
    srand(time(NULL));
    int random_strategy = rand() % strategy_count;

    printf("Generating random data...\n");
    snprintf(data, MAX_LEN, "Random Data %d", rand() % 100);

    printf("Executing random strategy...\n");
    strategies[random_strategy](data);

    return 0;
}