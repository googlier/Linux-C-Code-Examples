#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
    int instance_count;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton instance[MAX_INSTANCES];
    static int instance_created = 0;

    if (instance_created == 0) {
        instance[0].data = data;
        instance[0].instance_count = 1;
        instance_created = 1;
        return &instance[0];
    } else {
        instance[0].data += data;
        instance[0].instance_count++;
        return &instance[0];
    }
}

// Problem: Generate a random number between 1 and 100 and increment it by the current time in seconds

int main() {
    srand(time(NULL));
    int random_number = rand() % 100 + 1;
    int time_in_seconds = time(NULL);

    Singleton* singleton = getInstance(random_number + time_in_seconds);

    printf("Singleton Data: %d\n", singleton->data);
    printf("Instance Count: %d\n", singleton->instance_count);

    return 0;
}