#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Design Pattern: Factory Method
typedef struct {
    void (*execute)(int);
} Task;

void task1(int data) {
    printf("Task 1 executed with data: %d\n", data);
}

void task2(int data) {
    printf("Task 2 executed with data: %d\n", data);
}

Task* createTask(int type) {
    if (type == 1) {
        return (Task*)malloc(sizeof(Task));
        ((Task*)malloc(sizeof(Task)))->execute = task1;
    } else if (type == 2) {
        return (Task*)malloc(sizeof(Task));
        ((Task*)malloc(sizeof(Task)))->execute = task2;
    }
    return NULL;
}

int main() {
    srand(time(0));
    Task* tasks[SIZE];
    for (int i = 0; i < SIZE; i++) {
        tasks[i] = createTask(rand() % 2 + 1);
    }
    for (int i = 0; i < SIZE; i++) {
        tasks[i]->execute(i);
        free(tasks[i]);
    }
    return 0;
}