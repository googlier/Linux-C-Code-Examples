#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int value;
    int frequency;
} Element;

void countingSort(Element arr[], int n) {
    int max = arr[0].value;
    for (int i = 1; i < n; i++) {
        if (arr[i].value > max) {
            max = arr[i].value;
        }
    }
    Element *output = (Element *)malloc((max + 1) * sizeof(Element));
    for (int i = 0; i <= max; i++) {
        output[i].value = i;
        output[i].frequency = 0;
    }
    for (int i = 0; i < n; i++) {
        output[arr[i].value].frequency++;
    }
    for (int i = 1; i <= max; i++) {
        output[i].frequency += output[i - 1].frequency;
    }
    Element *temp = (Element *)malloc(n * sizeof(Element));
    for (int i = n - 1; i >= 0; i--) {
        temp[--output[arr[i].value].frequency] = arr[i];
    }
    for (int i = 0; i < n; i++) {
        arr[i] = temp[i];
    }
    free(output);
    free(temp);
}

int main() {
    srand(time(0));
    Element arr[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i].value = rand() % 100;
        arr[i].frequency = 1;
    }
    countingSort(arr, ARRAY_SIZE);
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", arr[i].value);
    }
    return 0;
}