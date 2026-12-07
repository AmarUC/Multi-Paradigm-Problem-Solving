#include <stdio.h>
#include <stdlib.h>

static int compare_ints(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    return (a > b) - (a < b);
}

static double calculate_mean(const int values[], size_t count) {
    long long sum = 0;
    for (size_t i = 0; i < count; ++i) sum += values[i];
    return (double)sum / (double)count;
}

static double calculate_median(const int values[], size_t count) {
    int *sorted = malloc(count * sizeof(*sorted));
    if (sorted == NULL) {
        fprintf(stderr, "Error: unable to allocate memory.\n");
        exit(EXIT_FAILURE);
    }
    for (size_t i = 0; i < count; ++i) sorted[i] = values[i];
    qsort(sorted, count, sizeof(*sorted), compare_ints);
    double median = count % 2 == 1
        ? (double)sorted[count / 2]
        : ((double)sorted[count / 2 - 1] + (double)sorted[count / 2]) / 2.0;
    free(sorted);
    return median;
}

static void calculate_modes(const int values[], size_t count) {
    int *sorted = malloc(count * sizeof(*sorted));
    if (sorted == NULL) {
        fprintf(stderr, "Error: unable to allocate memory.\n");
        exit(EXIT_FAILURE);
    }
    for (size_t i = 0; i < count; ++i) sorted[i] = values[i];
    qsort(sorted, count, sizeof(*sorted), compare_ints);

    size_t max_count = 0;
    for (size_t i = 0; i < count;) {
        size_t end = i + 1;
        while (end < count && sorted[end] == sorted[i]) ++end;
        size_t frequency = end - i;
        if (frequency > max_count) max_count = frequency;
        i = end;
    }
    printf("Mode: ");
    int first = 1;
    for (size_t i = 0; i < count;) {
        size_t end = i + 1;
        while (end < count && sorted[end] == sorted[i]) ++end;
        if (end - i == max_count) {
            printf("%s%d", first ? "" : ", ", sorted[i]);
            first = 0;
        }
        i = end;
    }
    printf("\n");
    free(sorted);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s INTEGER [INTEGER ...]\n", argv[0]);
        return EXIT_FAILURE;
    }
    size_t count = (size_t)(argc - 1);
    int *values = malloc(count * sizeof(*values));
    if (values == NULL) {
        fprintf(stderr, "Error: unable to allocate memory.\n");
        return EXIT_FAILURE;
    }
    for (size_t i = 0; i < count; ++i) {
        char *end = NULL;
        long parsed = strtol(argv[i + 1], &end, 10);
        if (end == argv[i + 1] || *end != '\0' || parsed < -2147483647L - 1 || parsed > 2147483647L) {
            fprintf(stderr, "Error: '%s' is not a valid 32-bit integer.\n", argv[i + 1]);
            free(values);
            return EXIT_FAILURE;
        }
        values[i] = (int)parsed;
    }
    printf("Mean: %.2f\n", calculate_mean(values, count));
    printf("Median: %.2f\n", calculate_median(values, count));
    calculate_modes(values, count);
    free(values);
    return EXIT_SUCCESS;
}
