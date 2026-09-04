#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

static int instance_count = 0;
static int* instances[MAX_INSTANCES];

int* getInstance(int data) {
    if (instance_count < MAX_INSTANCES) {
        instances[instance_count] = malloc(sizeof(int));
        *instances[instance_count] = data;
        instance_count++;
        return instances[instance_count - 1];
    } else {
        return NULL;
    }
}

void freeInstances() {
    for (int i = 0; i < instance_count; i++) {
        free(instances[i]);
    }
    instance_count = 0;
}

// Problem: Implement a function that generates a random string of length n and returns it.

int main() {
    srand(time(NULL));
    int n = 10; // Length of the random string
    char* randomString = malloc((n + 1) * sizeof(char));
    if (randomString == NULL) {
        printf("Memory allocation failed\n");
        return 1;
    }

    const char charset[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    for (int i = 0; i < n; i++) {
        randomString[i] = charset[rand() % (sizeof(charset) - 1)];
    }
    randomString[n] = '\0';

    printf("Random String: %s\n", randomString);

    free(randomString);
    freeInstances();

    return 0;
}