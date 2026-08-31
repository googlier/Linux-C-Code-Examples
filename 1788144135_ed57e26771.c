```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int (*get_data)(void);
} Singleton;

Singleton* singleton_instance = NULL;

int get_data(void) {
    return singleton_instance->data;
}

Singleton* get_singleton_instance(void) {
    if (singleton_instance == NULL) {
        singleton_instance = (Singleton*)malloc(sizeof(Singleton));
        singleton_instance->data = 0;
        singleton_instance->get_data = get_data;
    }
    return singleton_instance;
}

int main() {
    srand(time(0));
    int random_number = rand() % 100;
    
    Singleton* instance = get_singleton_instance();
    instance->data = random_number;
    
    printf("Random Number: %d\n", instance->get_data());
    
    return 0;
}
```