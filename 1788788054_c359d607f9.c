#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STR_LEN 100

typedef struct {
    char *data;
} StringHolder;

StringHolder *create_string_holder(const char *str) {
    StringHolder *holder = (StringHolder *)malloc(sizeof(StringHolder));
    holder->data = strdup(str);
    return holder;
}

void free_string_holder(StringHolder *holder) {
    free(holder->data);
    free(holder);
}

void reverse_string(StringHolder *holder) {
    int len = strlen(holder->data);
    for (int i = 0; i < len / 2; i++) {
        char temp = holder->data[i];
        holder->data[i] = holder->data[len - i - 1];
        holder->data[len - i - 1] = temp;
    }
}

int main() {
    srand(time(NULL));

    const char *original_str = "Hello, World!";
    StringHolder *holder = create_string_holder(original_str);

    reverse_string(holder);

    printf("Original: %s\n", original_str);
    printf("Reversed: %s\n", holder->data);

    free_string_holder(holder);

    return 0;
}