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
    for(int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = rand() % 100;
    }
    print_array(arr, ARRAY_SIZE);
    int* sorted_arr = merge_sort(arr, 0, ARRAY_SIZE - 1);
    print_array(sorted_arr, ARRAY_SIZE);
    free(sorted_arr);
    return 0;
}

int* merge_sort(int arr[], int l, int r) {
    if(l == r) {
        int* single = malloc(sizeof(int));
        single[0] = arr[l];
        return single;
    }
    int m = (l + r) / 2;
    int* left = merge_sort(arr, l, m);
    int* right = merge_sort(arr, m + 1, r);
    return merge(left, l, m, r, right);
}

int* merge(int arr[], int l, int m, int r, int* right) {
    int n1 = m - l + 1;
    int n2 = r - m;
    int* left = malloc(n1 * sizeof(int));
    for(int i = 0; i < n1; i++) {
        left[i] = arr[l + i];
    }
    for(int i = 0; i < n2; i++) {
        right[i] = arr[m + 1 + i];
    }
    int* result = malloc((n1 + n2) * sizeof(int));
    int i = 0, j = 0, k = l;
    while(i < n1 && j < n2) {
        if(left[i] <= right[j]) {
            result[k] = left[i];
            i++;
        } else {
            result[k] = right[j];
            j++;
        }
        k++;
    }
    while(i < n1) {
        result[k] = left[i];
        i++;
        k++;
    }
    while(j < n2) {
        result[k] = right[j];
        j++;
        k++;
    }
    free(left);
    free(right);
    return result;
}

void print_array(int arr[], int size) {
    for(int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}