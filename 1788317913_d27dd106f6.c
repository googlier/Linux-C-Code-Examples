#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 1000;
    return &instance;
}

int main() {
    srand(time(NULL));
    
    int array[ARRAY_SIZE];
    for(int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 1000;
    }
    
    Singleton* singleton = getInstance();
    int sum = 0;
    
    for(int i = 0; i < ARRAY_SIZE; i++) {
        if(array[i] < singleton->value) {
            sum += array[i];
        }
    }
    
    printf("Sum of elements less than singleton value: %d\n", sum);
    
    return 0;
}