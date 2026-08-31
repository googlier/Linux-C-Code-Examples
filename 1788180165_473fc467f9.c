#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 100

typedef struct {
    int id;
    char name[20];
} Object;

Object* object_factory(int id, char* name) {
    static Object pool[MAX_OBJECTS];
    static int count = 0;
    if (count < MAX_OBJECTS) {
        pool[count].id = id;
        strcpy(pool[count].name, name);
        return &pool[count++];
    } else {
        return NULL;
    }
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(void);
} Strategy;

void strategy_a(void) {
    printf("Executing Strategy A\n");
}

void strategy_b(void) {
    printf("Executing Strategy B\n");
}

Strategy strategies[] = {strategy_a, strategy_b};
int current_strategy = 0;

void change_strategy(void) {
    current_strategy = (current_strategy + 1) % 2;
}

// Command Design Pattern
typedef struct {
    void (*execute)(void);
} Command;

void command_execute(void) {
    strategies[current_strategy].execute();
}

int main() {
    srand(time(NULL));

    Object* obj1 = object_factory(1, "Object 1");
    Object* obj2 = object_factory(2, "Object 2");

    if (obj1 != NULL) {
        printf("Object created: ID=%d, Name=%s\n", obj1->id, obj1->name);
    }

    if (obj2 != NULL) {
        printf("Object created: ID=%d, Name=%s\n", obj2->id, obj2->name);
    }

    Command cmd = {command_execute};
    cmd.execute();

    change_strategy();
    cmd.execute();

    return 0;
}