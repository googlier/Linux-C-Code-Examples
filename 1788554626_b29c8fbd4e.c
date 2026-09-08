#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
    int (*get_value)(struct Singleton*);
    void (*set_value)(struct Singleton*, int);
} Singleton;

Singleton* get_instance();
void set_value(Singleton*, int);
int get_value(Singleton*);

Singleton* instance = NULL;

Singleton* get_instance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->get_value = get_value;
        instance->set_value = set_value;
        instance->value = 0;
    }
    return instance;
}

void set_value(Singleton* s, int val) {
    s->value = val;
}

int get_value(Singleton* s) {
    return s->value;
}

int main() {
    srand(time(NULL));
    Singleton* singleton = get_instance();
    int random_value = rand() % 100;
    singleton->set_value(singleton, random_value);
    printf("Random Value: %d\n", singleton->get_value(singleton));
    return 0;
}