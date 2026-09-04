#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define GET_SINGLETON(class_name, ...) \
class_name* instance = NULL; \
class_name* get_instance() { \
    if(instance == NULL) { \
        instance = new class_name(__VA_ARGS__); \
    } \
    return instance; \
}

class_name* new_class_name(int value) { \
    class_name* obj = (class_name*) malloc(sizeof(class_name)); \
    obj->value = value; \
    return obj; \
}

class_name {
    int value;
public:
    int get_value() { return value; }
};

GET_SINGLETON(class_name, int value)

// Problem: Implement a function that generates a random number between 1 and 100 and prints it

int main() {
    srand(time(0));
    int random_number = (rand() % 100) + 1;
    printf("Random Number: %d\n", random_number);
    return 0;
}