#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

static Singleton *instances[MAX_INSTANCES] = {NULL};
static int instance_count = 0;

Singleton* get_instance() {
    if (instance_count >= MAX_INSTANCES) {
        printf("Too many instances!\n");
        return NULL;
    }

    if (instances[instance_count] == NULL) {
        instances[instance_count] = (Singleton*)malloc(sizeof(Singleton));
        instances[instance_count]->data = rand() % 100;
    }

    return instances[instance_count++];
}

void free_instances() {
    for (int i = 0; i < instance_count; i++) {
        free(instances[i]);
    }
    instance_count = 0;
}

// Programming Problem: Generate and print 10 random numbers between 1 and 100, ensuring no number is repeated.

int main() {
    srand(time(NULL));

    int numbers[10];
    int count = 0;

    while (count < 10) {
        int random_num = rand() % 100 + 1;
        int found = 0;

        for (int i = 0; i < count; i++) {
            if (numbers[i] == random_num) {
                found = 1;
                break;
            }
        }

        if (!found) {
            numbers[count++] = random_num;
        }
    }

    for (int i = 0; i < 10; i++) {
        printf("%d ", numbers[i]);
    }

    printf("\n");

    free_instances();

    return 0;
}