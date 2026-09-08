#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
int instance_count = 0;

void* create_instance() {
    if (instance_count < MAX_INSTANCES) {
        instance_count++;
        return malloc(sizeof(int));
    } else {
        return NULL;
    }
}

void destroy_instance(void* instance) {
    if (instance != NULL) {
        free(instance);
        instance_count--;
    }
}

// Problem: Generate a random number between 1 and 100 and print it

int main() {
    srand(time(NULL));
    int random_number = rand() % 100 + 1;
    
    printf("Random Number: %d\n", random_number);
    
    return 0;
}