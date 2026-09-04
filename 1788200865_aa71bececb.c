#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
static struct Singleton {
    int data;
    struct Singleton *instance;
} singleton_instance = {0, NULL};

struct Singleton* getInstance(int data) {
    if (singleton_instance.instance == NULL) {
        singleton_instance.instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        singleton_instance.data = data;
    }
    return singleton_instance.instance;
}

// Problem: Generate a random number between 1 and 100 and print it

int main() {
    srand(time(NULL));
    int random_number = (rand() % 100) + 1;
    printf("Random Number: %d\n", random_number);
    return 0;
}