#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int (*fetchData)(void);
} Singleton;

Singleton* getInstance(void) {
    static Singleton instance;
    if (instance.fetchData == NULL) {
        instance.fetchData = fetchData;
        srand(time(NULL));
        instance.data = rand() % 100;
    }
    return &instance;
}

int fetchData(void) {
    return getInstance()->data;
}

int main(void) {
    printf("Random Number: %d\n", getInstance()->fetchData());
    printf("Random Number: %d\n", getInstance()->fetchData());
    return 0;
}