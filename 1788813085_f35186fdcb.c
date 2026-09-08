#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

static int instance_count = 0;
static int* shared_data;

int* getInstance() {
    if (instance_count < MAX_INSTANCES) {
        instance_count++;
        if (shared_data == NULL) {
            shared_data = (int*)malloc(sizeof(int));
            *shared_data = rand() % 100;
        }
        return shared_data;
    }
    return NULL;
}

// Strategy Design Pattern
typedef struct {
    int (*execute)(int);
} Strategy;

int addTen(int data) {
    return data + 10;
}

int multiplyByTwo(int data) {
    return data * 2;
}

void executeStrategy(Strategy* strategy, int data) {
    printf("Result: %d\n", strategy->execute(data));
}

int main() {
    srand(time(NULL));

    // Singleton Usage
    int* data = getInstance();
    if (data != NULL) {
        printf("Shared Data: %d\n", *data);
    } else {
        printf("Instance limit reached\n");
    }

    // Strategy Usage
    Strategy strategies[2] = { {addTen}, {multiplyByTwo} };
    executeStrategy(&strategies[rand() % 2], *data);

    return 0;
}