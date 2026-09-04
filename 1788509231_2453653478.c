#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
#define MAX_INSTANCES 1
static int instance_count = 0;
static void* singleton_instance = NULL;

void* create_singleton() {
    if (instance_count < MAX_INSTANCES) {
        singleton_instance = malloc(sizeof(int));
        * (int*)singleton_instance = rand();
        instance_count++;
        return singleton_instance;
    } else {
        return singleton_instance;
    }
}

void destroy_singleton() {
    if (singleton_instance != NULL) {
        free(singleton_instance);
        singleton_instance = NULL;
        instance_count = 0;
    }
}

// Problem: Implement a program that generates a random number and checks if it's prime

int is_prime(int num) {
    if (num <= 1) return 0;
    for (int i = 2; i * i <= num; i++) {
        if (num % i == 0) return 0;
    }
    return 1;
}

int main() {
    srand(time(0));

    void* singleton = create_singleton();
    int random_number = *(int*)singleton;

    printf("Random Number: %d\n", random_number);
    if (is_prime(random_number)) {
        printf("%d is a prime number\n", random_number);
    } else {
        printf("%d is not a prime number\n", random_number);
    }

    destroy_singleton();
    return 0;
}