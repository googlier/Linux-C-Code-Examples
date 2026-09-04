#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int (*get_data)(struct Singleton*);
} Singleton;

Singleton* getInstance() {
    static Singleton instance = {0};
    static int first_time = 1;
    if (first_time) {
        instance.get_data = &Singleton::getData;
        first_time = 0;
    }
    return &instance;
}

int Singleton::getData(Singleton* self) {
    return self->data;
}

void Singleton::setData(Singleton* self, int value) {
    self->data = value;
}

// Problem: Generate a random number between 1 and 100 and print it

int main() {
    srand(time(0));
    int random_number = rand() % 100 + 1;
    Singleton* singleton = getInstance();
    singleton->setData(singleton, random_number);
    printf("Random Number: %d\n", singleton->get_data(singleton));
    return 0;
}