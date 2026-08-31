```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int value;
} Singleton;

Singleton *instance = NULL;
int created = 0;

Singleton* getInstance(int value) {
    if (instance == NULL) {
        if (created < MAX_INSTANCE) {
            instance = (Singleton*)malloc(sizeof(Singleton));
            instance->value = value;
            created++;
        } else {
            printf("Instance limit reached\n");
            return NULL;
        }
    }
    return instance;
}

void freeInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

// Random Programming Problem: Generate a random number and check if it's prime

int isPrime(int n) {
    if (n <= 1) return 0;
    if (n <= 3) return 1;
    if (n % 2 == 0 || n % 3 == 0) return 0;
    for (int i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) return 0;
    }
    return 1;
}

int main() {
    srand(time(0));
    int randomNumber = rand() % 100 + 1;
    printf("Generated Number: %d\n", randomNumber);

    Singleton* singletonInstance = getInstance(randomNumber);
    if (singletonInstance != NULL) {
        printf("Is Prime: %s\n", isPrime(singletonInstance->value) ? "Yes" : "No");
        freeInstance();
    }

    return 0;
}
```