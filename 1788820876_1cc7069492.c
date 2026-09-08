#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct {
    int id;
    int value;
} Object;

Object* create_object(int id, int value) {
    static Object objects[MAX_OBJECTS];
    static int count = 0;
    if (count >= MAX_OBJECTS) return NULL;
    objects[count].id = id;
    objects[count].value = value;
    count++;
    return &objects[count - 1];
}

Object* get_object(int id) {
    static Object objects[MAX_OBJECTS];
    static int count = 0;
    for (int i = 0; i < count; i++) {
        if (objects[i].id == id) return &objects[i];
    }
    return NULL;
}

// Strategy Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategy1(int value) {
    printf("Executing strategy 1 with value: %d\n", value);
}

void strategy2(int value) {
    printf("Executing strategy 2 with value: %d\n", value);
}

Strategy strategies[] = {strategy1, strategy2};
int strategy_count = sizeof(strategies) / sizeof(strategies[0]);

// Main function
int main() {
    srand(time(NULL));
    int id = rand() % 100;
    int value = rand() % 100;

    Object* obj = create_object(id, value);
    if (obj == NULL) {
        printf("Failed to create object\n");
        return 1;
    }

    Strategy* strategy = &strategies[rand() % strategy_count];
    strategy->execute(value);

    return 0;
}