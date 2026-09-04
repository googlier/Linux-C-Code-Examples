#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STR_LEN 100

// Singleton Pattern
static int instance_count = 0;
char* get_random_string() {
    static char* strings[] = {"Hello", "World", "Programming", "Problem", "Solution"};
    static int index = 0;
    index = (index + 1) % 5;
    return strings[index];
}

// Factory Pattern
typedef struct {
    char* (*get_random_string)();
} RandomStringFactory;

RandomStringFactory* create_factory() {
    RandomStringFactory* factory = malloc(sizeof(RandomStringFactory));
    factory->get_random_string = get_random_string;
    return factory;
}

int main() {
    RandomStringFactory* factory = create_factory();
    for (int i = 0; i < 5; i++) {
        printf("%s\n", factory->get_random_string());
    }
    free(factory);
    return 0;
}