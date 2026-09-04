#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int value;
} Integer;

typedef struct {
    Integer* (*create)();
    void (*destroy)(Integer*);
} Factory;

Integer* Integer_create() {
    Integer* integer = (Integer*)malloc(sizeof(Integer));
    integer->value = rand() % 100;
    return integer;
}

void Integer_destroy(Integer* integer) {
    free(integer);
}

Factory Integer_factory = {Integer_create, Integer_destroy};

Integer* create_integer() {
    return Integer_factory.create();
}

void destroy_integer(Integer* integer) {
    Integer_factory.destroy(integer);
}

int main() {
    Integer* integer = create_integer();
    printf("Random Integer: %d\n", integer->value);
    destroy_integer(integer);
    return 0;
}