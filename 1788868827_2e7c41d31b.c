#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
static int instance = 0;
static int* get_instance() {
    if (instance == 0) {
        instance = (int*)malloc(sizeof(int));
        *instance = rand() % 100;
    }
    return instance;
}

// Problem: Generate a random number and store it as a singleton instance
int main() {
    srand(time(0));
    int* random_number = get_instance();
    printf("Random Number: %d\n", *random_number);
    return 0;
}