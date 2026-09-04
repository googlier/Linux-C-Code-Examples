#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

int* merge_sort(int arr[], int l, int r);
int* merge(int arr[], int l, int m, int r);
void print_array(int arr[], int size);

int main() {
    srand(time(NULL));
    int arr[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = rand() % 100;
    }
    printf("Original array:\n");
    print_array(arr, ARRAY_SIZE);
    int* sorted_arr = merge_sort(arr, 0, ARRAY_SIZE - 1);
    printf("Sorted array:\n");
    print_array(sorted_arr, ARRAY_SIZE);
    free(sorted_arr);
    return 0;
}

int* merge_sort(int arr[], int l, int r) {
    if (l < r) {
        int m = l + (r - l) / 2;
        int* left = merge_sort(arr, l, m);
        int* right = merge_sort(arr, m + 1, r);
        int* result = merge(left, m - l + 1, right, r - m);
        free(left);
        free(right);
        return result;
    }
    int* single = (int*)malloc(sizeof(int));
    single[0] = arr[l];
    return single;
}

int* merge(int arr[], int n, int brr[], int m) {
    int* result = (int*)malloc((n + m) * sizeof(int));
    int i = 0, j = 0, k = 0;
    while (i < n && j < m) {
        if (arr[i] < brr[j]) {
            result[k++] = arr[i++];
        } else {
            result[k++] = brr[j++];
        }
    }
    while (i < n) {
        result[k++] = arr[i++];
    }
    while (j < m) {
        result[k++] = brr[j++];
    }
    return result;
}

void print_array(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}