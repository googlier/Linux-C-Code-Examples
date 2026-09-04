#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Design Pattern: Factory Method
typedef struct {
    void (*execute)(int);
} Task;

void taskA(int data) {
    printf("Task A: %d\n", data);
}

void taskB(int data) {
    printf("Task B: %d\n", data);
}

Task* createTask(char* type) {
    if (strcmp(type, "A") == 0) {
        return (Task*)taskA;
    } else if (strcmp(type, "B") == 0) {
        return (Task*)taskB;
    }
    return NULL;
}

int main() {
    srand(time(0));
    Task* tasks[ARRAY_SIZE];
    char types[ARRAY_SIZE];

    // Randomly generate tasks
    for (int i = 0; i < ARRAY_SIZE; i++) {
        types[i] = rand() % 2 == 0 ? 'A' : 'B';
        tasks[i] = createTask(&types[i]);
    }

    // Execute tasks
    for (int i = 0; i < ARRAY_SIZE; i++) {
        tasks[i](i);
    }

    return 0;
}