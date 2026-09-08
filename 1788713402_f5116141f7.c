#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

static Singleton* instance = NULL;
static int instance_count = 0;

Singleton* getInstance(int value) {
    if (instance_count < MAX_INSTANCES) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = value;
        instance_count++;
    } else {
        printf("Maximum number of instances reached.\n");
    }
    return instance;
}

// Problem: Generate a random integer and ensure it's unique within a given range
void generateUniqueRandom(int range_start, int range_end) {
    srand(time(0));
    int random_number;
    do {
        random_number = rand() % (range_end - range_start + 1) + range_start;
    } while (getInstance(random_number) != NULL);
    getInstance(random_number)->data = random_number;
    printf("Unique random number: %d\n", random_number);
}

int main() {
    generateUniqueRandom(1, 100);
    return 0;
}