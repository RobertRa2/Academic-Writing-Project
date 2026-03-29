#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Sorting Algorithms

// Bubble Sort
void bubble_sort(double* arr, int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                double temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// Insertion Sort
void insertion_sort(double* arr, int n) {
    for (int i = 1; i < n; i++) {
        double key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

// Merge Sort   
void merge(double* arr, int l, int m, int r) {
    int n1 = m - l + 1;
    int n2 = r - m;
    double *L = malloc(n1 * sizeof(double));
    double *R = malloc(n2 * sizeof(double));

    for (int i = 0; i < n1; i++) L[i] = arr[l + i];
    for (int j = 0; j < n2; j++) R[j] = arr[m + 1 + j];

    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) arr[k++] = L[i++];
        else arr[k++] = R[j++];
    }
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];

    free(L); free(R);
}

void merge_sort(double* arr, int l, int r) {
    if (l < r) {
        int m = l + (r - l) / 2;
        merge_sort(arr, l, m);
        merge_sort(arr, m + 1, r);
        merge(arr, l, m, r);
    }
}

// Quick Sort
void quick_sort(double* arr, int low, int high) {
    if (low < high) {
        double pivot = arr[high];
        int i = (low - 1);
        for (int j = low; j < high; j++) {
            if (arr[j] < pivot) {
                i++;
                double temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
        double temp = arr[i + 1];
        arr[i + 1] = arr[high];
        arr[high] = temp;
        int pi = i + 1;

        quick_sort(arr, low, pi - 1);
        quick_sort(arr, pi + 1, high);
    }
}

void run_benchmark(const char* name, void (*sort_func)(double*, int), double* data, int n, FILE* out) {
    double* copy = malloc(n * sizeof(double));
    memcpy(copy, data, n * sizeof(double));

    clock_t start = clock();
    sort_func(copy, n);
    clock_t end = clock();

    double time_taken = (double)(end - start) / CLOCKS_PER_SEC;
    printf("%s Sort took: %f seconds\n", name, time_taken);
    

    free(copy);
}


int main() {
    const int MAX_ROWS = 100000; // Rows:
    const int NUM_METHODS = 4;
    const char *method_names[] = {"Bubble", "Insertion", "Merge", "Quick"};

    FILE *file = fopen("ListToSort.csv", "r");
    if (!file) {
        printf("Error: Could not open ListToSort.csv\n");
        return 1;
    }

    double *original_data = malloc(MAX_ROWS * sizeof(double));
    char line[1024];
    int count = 0;

    // Skip h and read 
    fgets(line, 1024, file);
    while (fgets(line, 1024, file) && count < MAX_ROWS) {
        original_data[count++] = strtod(line, NULL);
    }
    fclose(file);

    // Prepare 2D array to store results: [Method][Data]
    double **results = malloc(NUM_METHODS * sizeof(double *));
    double times[NUM_METHODS];

    for (int i = 0; i < NUM_METHODS; i++) {
        results[i] = malloc(count * sizeof(double));
        memcpy(results[i], original_data, count * sizeof(double));

        clock_t start = clock();
        if (i == 0) bubble_sort(results[i], count);
        else if (i == 1) insertion_sort(results[i], count);
        else if (i == 2) merge_sort(results[i], 0, count - 1);
        else if (i == 3) quick_sort(results[i], 0, count - 1);
        clock_t end = clock();

        times[i] = (double)(end - start) / CLOCKS_PER_SEC;
    }

   // Write results to CSV
    FILE *out_file = fopen("SortedListC.csv", "w");
    if (!out_file) {
        printf("Error: Could not create output file.\n");
        return 1;
    }

    // Headers
    for (int i = 0; i < NUM_METHODS; i++) {
        fprintf(out_file, "%s%s", method_names[i], (i == NUM_METHODS - 1) ? "" : ",");
    }
    fprintf(out_file, "\n");

    // Times
    for (int i = 0; i < NUM_METHODS; i++) {
        fprintf(out_file, "%fs%s", times[i], (i == NUM_METHODS - 1) ? "" : ",");
    }
    fprintf(out_file, "\n");

    // Sorted Data Rows
    for (int r = 0; r < count; r++) {
        for (int c = 0; c < NUM_METHODS; c++) {
            fprintf(out_file, "%f%s", results[c][r], (c == NUM_METHODS - 1) ? "" : ",");
        }
        fprintf(out_file, "\n");
    }

    fclose(out_file);
    printf("Benchmark complete. Results saved to SortedListC.csv\n");

    // Clean
    for (int i = 0; i < NUM_METHODS; i++) free(results[i]);
    free(results);
    free(original_data);

    return 0;
}