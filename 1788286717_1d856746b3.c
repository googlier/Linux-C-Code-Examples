#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Singleton Design Pattern
typedef struct {
    int data[MAX];
    int count;
    int next;
} RandomGenerator;

RandomGenerator* getInstance() {
    static RandomGenerator instance;
    static int initialized = 0;

    if (!initialized) {
        instance.count = 0;
        instance.next = 0;
        for (int i = 0; i < MAX; i++) {
            instance.data[i] = rand() % MAX;
        }
        initialized = 1;
    }

    return &instance;
}

int getNextRandomNumber() {
    RandomGenerator* rg = getInstance();
    int index = rg->next;
    rg->next = (rg->next + 1) % MAX;
    return rg->data[index];
}

int main() {
    srand(time(NULL));

    printf("Random number from Singleton: %d\n", getNextRandomNumber());
    printf("Random number from Singleton: %d\n", getNextRandomNumber());

    return 0;
}