#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int random_number(int min, int max) {
    return min + rand() % (max - min + 1);
}

typedef struct {
    int number;
} Number;

typedef struct {
    Number *numbers;
    int count;
} NumberArray;

NumberArray create_number_array(int size) {
    NumberArray array;
    array.numbers = (Number *)malloc(size * sizeof(Number));
    array.count = size;
    for (int i = 0; i < size; i++) {
        array.numbers[i].number = random_number(1, 100);
    }
    return array;
}

void shuffle_number_array(NumberArray *array) {
    srand(time(NULL));
    for (int i = array->count - 1; i > 0; i--) {
        int j = random_number(0, i);
        Number temp = array->numbers[i];
        array->numbers[i] = array->numbers[j];
        array->numbers[j] = temp;
    }
}

void print_number_array(NumberArray array) {
    for (int i = 0; i < array.count; i++) {
        printf("%d ", array.numbers[i].number);
    }
    printf("\n");
}

int main() {
    NumberArray array = create_number_array(10);
    printf("Original array: ");
    print_number_array(array);
    shuffle_number_array(&array);
    printf("Shuffled array: ");
    print_number_array(array);
    return 0;
}