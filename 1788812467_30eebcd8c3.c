#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
typedef struct {
    int data;
    int (*get_data)(struct Singleton*);
} Singleton;

Singleton* instance = NULL;

Singleton* get_instance(int data) {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->get_data = &Singleton_get_data;
    }
    return instance;
}

int Singleton_get_data(Singleton* self) {
    return self->data;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int*);
} Strategy;

void strategy1(int* data) {
    printf("Executing Strategy 1: Data * 2\n");
    for (int i = 0; i < SIZE; i++) {
        data[i] *= 2;
    }
}

void strategy2(int* data) {
    printf("Executing Strategy 2: Data + 5\n");
    for (int i = 0; i < SIZE; i++) {
        data[i] += 5;
    }
}

void strategy3(int* data) {
    printf("Executing Strategy 3: Data % 3\n");
    for (int i = 0; i < SIZE; i++) {
        data[i] %= 3;
    }
}

Strategy strategies[] = {strategy1, strategy2, strategy3};
int strategy_count = sizeof(strategies) / sizeof(strategies[0]);

// Command Design Pattern
typedef struct {
    Strategy* strategy;
    int data[SIZE];
} Command;

void execute_command(Command* command) {
    command->strategy->execute(command->data);
}

int main() {
    srand(time(NULL));
    int data[SIZE];
    for (int i = 0; i < SIZE; i++) {
        data[i] = rand() % 100;
    }

    Singleton* singleton = get_instance(data[0]);
    printf("Singleton Data: %d\n", singleton->get_data(singleton));

    Strategy* selected_strategy = &strategies[rand() % strategy_count];
    Command command = {selected_strategy, data};
    execute_command(&command);

    for (int i = 0; i < SIZE; i++) {
        printf("Data[%d]: %d\n", i, data[i]);
    }

    free(instance);
    return 0;
}