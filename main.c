#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

static void bubble_sort(int *array, size_t size) {
    for (size_t i = 0; i < size; ++i) {
        for (size_t j = 0; j + 1 < size - i; ++j) {
            if (array[j] > array[j + 1]) {
                int temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }
}

static void quicksort_recursive(int *array, int left, int right) {
    int i = left;
    int j = right;
    int pivot = array[left + (right - left) / 2];

    while (i <= j) {
        while (array[i] < pivot) {
            ++i;
        }
        while (array[j] > pivot) {
            --j;
        }
        if (i <= j) {
            int temp = array[i];
            array[i] = array[j];
            array[j] = temp;
            ++i;
            --j;
        }
    }

    if (left < j) {
        quicksort_recursive(array, left, j);
    }
    if (i < right) {
        quicksort_recursive(array, i, right);
    }
}

static void quicksort(int *array, size_t size) {
    if (size > 0) {
        quicksort_recursive(array, 0, (int)size - 1);
    }
}

static int is_sorted(const int *array, size_t size) {
    for (size_t i = 1; i < size; ++i) {
        if (array[i - 1] > array[i]) {
            return 0;
        }
    }
    return 1;
}

static double now_seconds(void) {
    LARGE_INTEGER frequency;
    LARGE_INTEGER counter;
    QueryPerformanceFrequency(&frequency);
    QueryPerformanceCounter(&counter);
    return (double)counter.QuadPart / (double)frequency.QuadPart;
}

static void fill_random_array(int *array, size_t size) {
    for (size_t i = 0; i < size; ++i) {
        array[i] = rand() % 100000;
    }
}

static double benchmark_sort(void (*sort_fn)(int *, size_t), const int *source, int *work, size_t size) {
    memcpy(work, source, size * sizeof(int));
    double start = now_seconds();
    sort_fn(work, size);
    double end = now_seconds();
    return end - start;
}

static void run_benchmark(FILE *csv, size_t size) {
    int *source = (int *)malloc(size * sizeof(int));
    int *work = (int *)malloc(size * sizeof(int));

    if (source == NULL || work == NULL) {
        fprintf(stderr, "Falha ao alocar memoria para %zu elementos.\n", size);
        free(source);
        free(work);
        exit(EXIT_FAILURE);
    }

    fill_random_array(source, size);

    double bubble_time = benchmark_sort(bubble_sort, source, work, size);
    int bubble_ok = is_sorted(work, size);

    double quick_time = benchmark_sort(quicksort, source, work, size);
    int quick_ok = is_sorted(work, size);

    printf("\nTamanho do array: %zu\n", size);
    printf("Algoritmo           Tempo (s)   Ordenado\n");
    printf("----------------------------------------\n");
    printf("Bubble Sort         %10.6f   %s\n", bubble_time, bubble_ok ? "sim" : "nao");
    printf("Quick Sort          %10.6f   %s\n", quick_time, quick_ok ? "sim" : "nao");

    fprintf(csv, "%zu,Bubble Sort,%.6f,%s\n", size, bubble_time, bubble_ok ? "sim" : "nao");
    fprintf(csv, "%zu,Quick Sort,%.6f,%s\n", size, quick_time, quick_ok ? "sim" : "nao");

    free(source);
    free(work);
}

int main(void) {
    FILE *csv = fopen("resultados.csv", "w");

    if (csv == NULL) {
        fprintf(stderr, "Falha ao criar resultados.csv.\n");
        return EXIT_FAILURE;
    }

    fprintf(csv, "tamanho,algoritmo,tempo_segundos,ordenado\n");

    srand(42);

    printf("Comparacao de algoritmos de ordenacao em C\n");
    printf("Semente fixa para reproducibilidade: 42\n");

    run_benchmark(csv, 1000);
    run_benchmark(csv, 10000);

    fclose(csv);

    printf("\nPressione ENTER para sair...\n");
    fflush(stdout);
    getchar();

    return 0;
}
