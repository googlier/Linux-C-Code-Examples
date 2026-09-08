#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int (*add)(int, int);
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = 0;
        instance.add = (int (*)(int, int))(&instance.data += &instance.data);
        initialized = 1;
    }
    return &instance;
}

int main() {
    srand(time(0));
    int num1 = rand() % 100;
    int num2 = rand() % 100;
    
    Singleton* singleton = getInstance();
    singleton->data = num1;
    int result = singleton->add(num2, num1);
    
    printf("Result: %d\n", result);
    
    return 0;
}