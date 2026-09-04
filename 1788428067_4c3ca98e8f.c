#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
    int (*get_value)();
    void (*set_value)(int);
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = 0;
        instance->get_value = &getInstance->value;
        instance->set_value = &set_value;
    }
    return instance;
}

void set_value(int value) {
    getInstance()->value = value;
}

int main() {
    srand(time(NULL));
    int random_value = rand() % 100;
    getInstance()->set_value(random_value);
    printf("Random Value: %d\n", getInstance()->get_value());
    return 0;
}