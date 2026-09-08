#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void* create(int (*factory)(int));
int (*factory(int))(int);
int factory1(int x) { return x * 2; }
int factory2(int x) { return x + 5; }
int factory3(int x) { return x - 3; }

int main() {
    srand(time(0));
    int (*factories[])(int) = {factory1, factory2, factory3};
    int factory_index = rand() % 3;
    int input = rand() % 100;
    void* factory = create(factory_index);
    int result = ((int (*)(int))factory)(input);
    printf("Input: %d, Result: %d\n", input, result);
    free(factory);
    return 0;
}

void* create(int factory_index) {
    int (*factory)(int) = factories[factory_index];
    void* ptr = malloc(sizeof(int (*)(int)));
    *(int (*)(int)*)ptr = factory;
    return ptr;
}