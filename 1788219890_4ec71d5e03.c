#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int (*get_data)(void);
    void (*set_data)(int);
} Singleton;

Singleton* getInstance() {
    static Singleton instance = {0, 0, 0};
    static int initialized = 0;

    if (!initialized) {
        srand(time(NULL));
        instance.data = rand() % 100;
        instance.get_data = &getInstance->data;
        instance.set_data = (void (*)(int)) (&getInstance->data =);
        initialized = 1;
    }

    return &instance;
}

int main() {
    Singleton* singleton = getInstance();
    printf("Initial Data: %d\n", singleton->data);
    singleton->set_data(42);
    printf("Updated Data: %d\n", singleton->get_data());
    return 0;
}