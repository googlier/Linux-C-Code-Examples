#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Factory Method Design Pattern
typedef struct {
    void (*execute)(int*);
} Task;

void task1(int* array) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = array[i] * 2;
    }
}

void task2(int* array) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = array[i] + 5;
    }
}

Task* createTask(int taskNumber) {
    Task* task;
    if (taskNumber == 1) {
        task = (Task*)malloc(sizeof(Task));
        task->execute = task1;
    } else if (taskNumber == 2) {
        task = (Task*)malloc(sizeof(Task));
        task->execute = task2;
    }
    return task;
}

// Singleton Design Pattern
typedef struct {
    int* array;
} ArrayManager;

ArrayManager* getInstance() {
    static ArrayManager instance;
    static int initialized = 0;
    if (!initialized) {
        instance.array = (int*)malloc(sizeof(int) * ARRAY_SIZE);
        srand(time(NULL));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance.array[i] = rand() % 100;
        }
        initialized = 1;
    }
    return &instance;
}

int main() {
    ArrayManager* manager = getInstance();
    Task* task = createTask(rand() % 2 + 1);
    task->execute(manager->array);
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", manager->array[i]);
    }
    printf("\n");
    free(task);
    return 0;
}