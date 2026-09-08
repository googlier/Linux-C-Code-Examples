#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int number;
} Number;

typedef struct {
    Number *numbers;
    int count;
} NumberList;

Number* create_number(int num) {
    Number *n = (Number*)malloc(sizeof(Number));
    n->number = num;
    return n;
}

NumberList* create_number_list(int count) {
    NumberList *list = (NumberList*)malloc(sizeof(NumberList));
    list->numbers = (Number*)malloc(count * sizeof(Number));
    list->count = count;
    return list;
}

void add_number_to_list(NumberList *list, int num) {
    if (list->count == 0) {
        list->numbers[0] = *create_number(num);
        list->count++;
    } else {
        list->numbers[list->count] = *create_number(num);
        list->count++;
    }
}

int sum_numbers(NumberList *list) {
    int sum = 0;
    for (int i = 0; i < list->count; i++) {
        sum += list->numbers[i].number;
    }
    return sum;
}

void free_number(Number *n) {
    free(n);
}

void free_number_list(NumberList *list) {
    for (int i = 0; i < list->count; i++) {
        free_number(&list->numbers[i]);
    }
    free(list->numbers);
    free(list);
}

int main() {
    srand(time(0));
    NumberList *list = create_number_list(5);
    for (int i = 0; i < 5; i++) {
        add_number_to_list(list, rand() % MAX_NUM);
    }
    printf("Sum of numbers: %d\n", sum_numbers(list));
    free_number_list(list);
    return 0;
}