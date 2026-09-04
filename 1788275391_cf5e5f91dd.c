#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 100

typedef struct {
    char** strings;
    int count;
} StringBag;

StringBag* create_string_bag(int size) {
    StringBag* bag = (StringBag*)malloc(sizeof(StringBag));
    bag->strings = (char**)malloc(size * sizeof(char*));
    bag->count = 0;
    return bag;
}

void add_string(StringBag* bag, const char* str) {
    if (bag->count < size) {
        bag->strings[bag->count] = strdup(str);
        bag->count++;
    }
}

char* remove_random_string(StringBag* bag) {
    if (bag->count == 0) {
        return NULL;
    }
    int index = rand() % bag->count;
    char* removed = bag->strings[index];
    bag->strings[index] = bag->strings[bag->count - 1];
    bag->count--;
    return removed;
}

void free_string_bag(StringBag* bag) {
    for (int i = 0; i < bag->count; i++) {
        free(bag->strings[i]);
    }
    free(bag->strings);
    free(bag);
}

void print_bag(StringBag* bag) {
    printf("String Bag:\n");
    for (int i = 0; i < bag->count; i++) {
        printf("%s\n", bag->strings[i]);
    }
}

int main() {
    srand(time(NULL));
    StringBag* bag = create_string_bag(5);
    add_string(bag, "Hello");
    add_string(bag, "World");
    add_string(bag, "C");
    add_string(bag, "Programming");
    add_string(bag, "Design");
    print_bag(bag);
    printf("Removed: %s\n", remove_random_string(bag));
    print_bag(bag);
    free_string_bag(bag);
    return 0;
}