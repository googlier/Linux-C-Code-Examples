#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
// Ensures a class has only one instance and provides a global point of access to it.

// Singleton instance
static int* single_instance = NULL;

// Function to get the singleton instance
int* get_singleton_instance() {
    if (single_instance == NULL) {
        single_instance = (int*)malloc(sizeof(int));
        *single_instance = 0;
    }
    return single_instance;
}

// Function to increment the value of the singleton instance
void increment_singleton_instance() {
    int* instance = get_singleton_instance();
    (*instance)++;
}

int main() {
    srand(time(0));
    int random_number = rand() % 100;
    increment_singleton_instance();
    printf("Random number: %d\n", random_number);
    printf("Singleton instance: %d\n", *get_singleton_instance());
    return 0;
}