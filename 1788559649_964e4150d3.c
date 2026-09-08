#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_VALUE 100

// Singleton instance
static int* singleton_instance = NULL;

// Function to get the Singleton instance
int* get_singleton_instance() {
    if (singleton_instance == NULL) {
        singleton_instance = (int*)malloc(sizeof(int));
        *singleton_instance = rand() % MAX_VALUE;
    }
    return singleton_instance;
}

// Function to free the Singleton instance
void free_singleton_instance() {
    if (singleton_instance != NULL) {
        free(singleton_instance);
        singleton_instance = NULL;
    }
}

// Function to display the Singleton instance value
void display_singleton_instance() {
    int* instance = get_singleton_instance();
    if (instance != NULL) {
        printf("Singleton Instance Value: %d\n", *instance);
    } else {
        printf("Singleton Instance is NULL\n");
    }
}

int main() {
    srand(time(NULL));
    display_singleton_instance();
    free_singleton_instance();
    return 0;
}