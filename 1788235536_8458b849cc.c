#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1
int instance_count = 0;

void* Singleton(void) {
    if (instance_count >= MAX_INSTANCE) {
        printf("Instance limit reached\n");
        return NULL;
    }
    instance_count++;
    printf("Instance created\n");
    return (void*)1;
}

int main() {
    srand(time(NULL));
    int num_requests = rand() % 5 + 1; // Random number of requests from 1 to 5

    for (int i = 0; i < num_requests; i++) {
        Singleton();
    }

    return 0;
}