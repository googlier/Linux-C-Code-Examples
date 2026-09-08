#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

static int instance_count = 0;
static void* instances[MAX_INSTANCES];

void* SingletonCreate(size_t size) {
    if (instance_count >= MAX_INSTANCES) {
        return NULL;
    }
    void* instance = malloc(size);
    instances[instance_count++] = instance;
    return instance;
}

void SingletonDestroy(void* instance) {
    for (int i = 0; i < instance_count; i++) {
        if (instances[i] == instance) {
            free(instances[i]);
            instances[i] = NULL;
            instance_count--;
            return;
        }
    }
}

// Problem: Generate a random string of length n
char* GenerateRandomString(int n) {
    char* string = (char*)SingletonCreate(n + 1);
    if (string == NULL) {
        return NULL;
    }
    const char charset[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    for (int i = 0; i < n; i++) {
        string[i] = charset[rand() % (sizeof(charset) - 1)];
    }
    string[n] = '\0';
    return string;
}

int main() {
    srand(time(0));
    int length = 10;
    char* randomString = GenerateRandomString(length);
    if (randomString != NULL) {
        printf("Random String: %s\n", randomString);
        SingletonDestroy(randomString);
    } else {
        printf("Failed to generate random string\n");
    }
    return 0;
}