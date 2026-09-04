#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
} Singleton;

Singleton* instance = NULL;
int instance_count = 0;

Singleton* get_instance() {
    if (instance_count < MAX_INSTANCES) {
        if (instance == NULL) {
            instance = (Singleton*)malloc(sizeof(Singleton));
            if (instance == NULL) {
                printf("Memory allocation failed\n");
                exit(1);
            }
            instance->data = 0;
            instance_count++;
        }
    } else {
        printf("Instance limit reached\n");
        exit(1);
    }
    return instance;
}

int main() {
    srand(time(NULL));

    // Generate a random number
    int random_number = rand() % 100 + 1;

    // Use Singleton Pattern
    Singleton* singleton = get_instance();
    singleton->data = random_number;

    printf("Random Number: %d\n", singleton->data);

    return 0;
}