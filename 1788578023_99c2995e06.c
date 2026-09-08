#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_NUMBERS 100

typedef struct {
    int numbers[MAX_NUMBERS];
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.count == 0) {
        for (int i = 0; i < MAX_NUMBERS; i++) {
            instance.numbers[i] = rand() % 100;
        }
        instance.count = 1;
    }
    return &instance;
}

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    
    for (int i = 0; i < MAX_NUMBERS; i++) {
        printf("%d ", singleton->numbers[i]);
    }
    
    return 0;
}