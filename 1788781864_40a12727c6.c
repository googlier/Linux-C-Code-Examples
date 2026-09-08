#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

static int instance_count = 0;
static void* instances[MAX_INSTANCES] = {NULL};

void* SingletonGetInstance() {
    if (instance_count < MAX_INSTANCES) {
        if (instances[instance_count] == NULL) {
            instances[instance_count] = malloc(sizeof(int));
            if (instances[instance_count] != NULL) {
                instance_count++;
            }
        }
    }
    return instances[instance_count - 1];
}

void SingletonFreeInstance() {
    if (instance_count > 0) {
        free(instances[instance_count - 1]);
        instances[instance_count - 1] = NULL;
        instance_count--;
    }
}

// Problem: Implement a function to generate a random number between two given numbers

int GenerateRandomNumber(int min, int max) {
    if (min > max) {
        return -1; // Invalid range
    }
    srand(time(NULL)); // Seed for random number generation
    return min + rand() % (max - min + 1);
}

int main() {
    int min = 1, max = 100;
    int random_number = GenerateRandomNumber(min, max);
    if (random_number != -1) {
        printf("Random Number between %d and %d: %d\n", min, max, random_number);
    } else {
        printf("Invalid range\n");
    }
    return 0;
}