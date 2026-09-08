#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SINGLETON_INSTANCE(name) static name* instance = NULL
#define GET_INSTANCE(name) (instance == NULL ? (instance = create_##name()) : instance)
#define CREATE_FUNCTION(name) name* create_##name()

CREATE_FUNCTION(Singleton) {
    static Singleton instance;
    return &instance;
}

int main() {
    srand(time(NULL));
    int random_number = rand() % 100;
    printf("Random number: %d\n", random_number);
    Singleton* singleton = GET_INSTANCE(Singleton);
    printf("Singleton instance address: %p\n", (void*)singleton);
    return 0;
}