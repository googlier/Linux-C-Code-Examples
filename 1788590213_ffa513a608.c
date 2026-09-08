#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
#define MAX_INSTANCES 10
typedef struct {
    int instance_count;
    int instances[MAX_INSTANCES];
} Singleton;

Singleton* get_singleton() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->instance_count = 0;
        srand(time(NULL));
    }
    if (instance->instance_count >= MAX_INSTANCES) {
        fprintf(stderr, "Too many instances\n");
        exit(1);
    }
    instance->instances[instance->instance_count] = rand();
    instance->instance_count++;
    return instance;
}

// Problem: Generate a random number and check if it's prime
int is_prime(int num) {
    if (num <= 1) return 0;
    for (int i = 2; i * i <= num; i++) {
        if (num % i == 0) return 0;
    }
    return 1;
}

int main() {
    Singleton* singleton = get_singleton();
    int random_number = singleton->instances[0];
    printf("Random number: %d\n", random_number);
    if (is_prime(random_number)) {
        printf("%d is a prime number\n", random_number);
    } else {
        printf("%d is not a prime number\n", random_number);
    }
    return 0;
}