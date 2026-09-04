#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
struct Singleton {
    int data;
    static struct Singleton* instance;
    static void* getInstance() {
        if(instance == NULL) {
            instance = (struct Singleton*) malloc(sizeof(struct Singleton));
            instance->data = rand() % 100;
        }
        return instance;
    }
};

struct Singleton* Singleton::instance = NULL;

// Strategy Design Pattern
typedef void (*Strategy)();

void Strategy1() {
    struct Singleton* singleton = (struct Singleton*) Singleton::getInstance();
    printf("Strategy 1: %d\n", singleton->data);
}

void Strategy2() {
    struct Singleton* singleton = (struct Singleton*) Singleton::getInstance();
    printf("Strategy 2: %d\n", singleton->data * 2);
}

void Strategy3() {
    struct Singleton* singleton = (struct Singleton*) Singleton::getInstance();
    printf("Strategy 3: %d\n", singleton->data + 50);
}

int main() {
    srand(time(0));
    Strategy strategies[SIZE] = {Strategy1, Strategy2, Strategy3};
    int index = rand() % SIZE;
    strategies[index]();
    return 0;
}