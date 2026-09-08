#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Number;

typedef struct {
    Number* numbers;
    int size;
} NumberList;

Number* createNumber(int value) {
    Number* num = (Number*)malloc(sizeof(Number));
    num->value = value;
    return num;
}

NumberList* createNumberList() {
    NumberList* list = (NumberList*)malloc(sizeof(NumberList));
    list->numbers = NULL;
    list->size = 0;
    return list;
}

void addNumberToList(NumberList* list, Number* num) {
    list->numbers = (Number*)realloc(list->numbers, (list->size + 1) * sizeof(Number));
    list->numbers[list->size] = *num;
    list->size++;
}

void freeNumberList(NumberList* list) {
    free(list->numbers);
    free(list);
}

void bubbleSort(NumberList* list) {
    for (int i = 0; i < list->size - 1; i++) {
        for (int j = 0; j < list->size - i - 1; j++) {
            if (list->numbers[j].value > list->numbers[j + 1].value) {
                Number temp = list->numbers[j];
                list->numbers[j] = list->numbers[j + 1];
                list->numbers[j + 1] = temp;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    NumberList* list = createNumberList();
    for (int i = 0; i < 10; i++) {
        addNumberToList(list, createNumber(rand() % 100));
    }

    printf("Original list:\n");
    for (int i = 0; i < list->size; i++) {
        printf("%d ", list->numbers[i].value);
    }
    printf("\n");

    bubbleSort(list);

    printf("Sorted list:\n");
    for (int i = 0; i < list->size; i++) {
        printf("%d ", list->numbers[i].value);
    }
    printf("\n");

    freeNumberList(list);

    return 0;
}