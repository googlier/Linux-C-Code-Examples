#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int data;
    static struct Singleton* instance;
    struct Singleton* getInstance() {
        if (instance == NULL) {
            instance = (struct Singleton*) malloc(sizeof(struct Singleton));
            instance->data = rand() % 100;
        }
        return instance;
    }
};

struct Singleton* Singleton::instance = NULL;

// Function to simulate a task
void performTask() {
    struct Singleton* singleton = Singleton::getInstance();
    printf("Task performed with data: %d\n", singleton->data);
}

int main() {
    srand(time(NULL));
    performTask();
    performTask();
    return 0;
}