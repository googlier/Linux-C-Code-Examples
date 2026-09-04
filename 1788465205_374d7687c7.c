#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

// Singleton Design Pattern
static FILE* file_instance = NULL;

FILE* get_file_instance() {
    if (file_instance == NULL) {
        file_instance = fopen("example.txt", "w");
    }
    return file_instance;
}

void set_file_instance(FILE* file) {
    file_instance = file;
}

// Strategy Pattern
typedef struct {
    void (*execute)(int, int);
} Strategy;

void add(int a, int b) {
    printf("%d + %d = %d\n", a, b, a + b);
}

void subtract(int a, int b) {
    printf("%d - %d = %d\n", a, b, a - b);
}

Strategy strategies[] = {
    {add},
    {subtract}
};

// Factory Pattern
typedef struct {
    void (*create)(Strategy*);
} Creator;

void create_strategy_add(Strategy* strategy) {
    strategy->execute = add;
}

void create_strategy_subtract(Strategy* strategy) {
    strategy->execute = subtract;
}

Creator creators[] = {
    {create_strategy_add},
    {create_strategy_subtract}
};

int main() {
    int choice = rand() % 2;
    Strategy strategy;
    Creator* creator = &creators[choice];

    creator->create(&strategy);

    int num1 = rand() % 100;
    int num2 = rand() % 100;

    FILE* file = get_file_instance();
    fprintf(file, "Numbers: %d, %d\n", num1, num2);
    fclose(file);

    strategy.execute(num1, num2);

    return 0;
}