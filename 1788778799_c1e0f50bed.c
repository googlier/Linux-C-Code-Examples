#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Number;

Number* create_number(int value) {
    Number* num = (Number*)malloc(sizeof(Number));
    num->value = value;
    return num;
}

void destroy_number(Number* num) {
    free(num);
}

void print_number(Number* num) {
    printf("Number: %d\n", num->value);
}

typedef struct {
    Number* number;
    void (*print)(Number*);
} Printer;

Printer* create_printer(Number* number) {
    Printer* printer = (Printer*)malloc(sizeof(Printer));
    printer->number = number;
    printer->print = print_number;
    return printer;
}

void destroy_printer(Printer* printer) {
    destroy_number(printer->number);
    free(printer);
}

void execute(Printer* printer) {
    printer->print(printer->number);
}

int main() {
    srand(time(NULL));
    Number* num = create_number(rand() % 100);
    Printer* printer = create_printer(num);
    execute(printer);
    destroy_printer(printer);
    return 0;
}