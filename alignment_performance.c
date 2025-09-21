#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdint.h>
#include <string.h>

#define ARRAY_SIZE 10000000
#define ITERATIONS 100
#define CACHE_LINE_SIZE 64

void print_separator(const char* title) {
    printf("\n========== %s ==========\n", title);
}

double measure_time(struct timespec start, struct timespec end) {
    return (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;
}

void test_aligned_vs_unaligned() {
    print_separator("Aligned vs Unaligned Access");

    uint8_t* buffer = malloc(ARRAY_SIZE * sizeof(uint64_t) + 8);
    if (!buffer) {
        printf("Failed to allocate memory\n");
        return;
    }

    uint64_t* aligned_ptr = (uint64_t*)((uintptr_t)(buffer + 7) & ~7);
    uint64_t* unaligned_ptr = (uint64_t*)(((uint8_t*)aligned_ptr) + 1);

    printf("\nAligned pointer:   %p (address %% 8 = %lu)\n",
           (void*)aligned_ptr, (uintptr_t)aligned_ptr % 8);
    printf("Unaligned pointer: %p (address %% 8 = %lu)\n",
           (void*)unaligned_ptr, (uintptr_t)unaligned_ptr % 8);

    struct timespec start, end;
    volatile uint64_t sum = 0;

    clock_gettime(CLOCK_MONOTONIC, &start);
    for (int iter = 0; iter < ITERATIONS; iter++) {
        for (int i = 0; i < ARRAY_SIZE / 8; i++) {
            aligned_ptr[i] = i;
            sum += aligned_ptr[i];
        }
    }
    clock_gettime(CLOCK_MONOTONIC, &end);
    double aligned_time = measure_time(start, end);

    sum = 0;
    clock_gettime(CLOCK_MONOTONIC, &start);
    for (int iter = 0; iter < ITERATIONS; iter++) {
        for (int i = 0; i < ARRAY_SIZE / 8; i++) {
            unaligned_ptr[i] = i;
            sum += unaligned_ptr[i];
        }
    }
    clock_gettime(CLOCK_MONOTONIC, &end);
    double unaligned_time = measure_time(start, end);

    printf("\nResults:\n");
    printf("  Aligned access:   %.3f seconds\n", aligned_time);
    printf("  Unaligned access: %.3f seconds\n", unaligned_time);
    printf("  Performance difference: %.1f%% slower\n",
           ((unaligned_time - aligned_time) / aligned_time) * 100);

    free(buffer);
}

struct CacheLineAligned {
    uint64_t data;
    char padding[CACHE_LINE_SIZE - sizeof(uint64_t)];
} __attribute__((aligned(CACHE_LINE_SIZE)));

struct NotCacheLineAligned {
    uint64_t data;
};

void test_cache_line_effects() {
    print_separator("Cache Line Effects (False Sharing)");

    const int num_elements = 8;

    struct CacheLineAligned* aligned_array =
        aligned_alloc(CACHE_LINE_SIZE, num_elements * sizeof(struct CacheLineAligned));
    struct NotCacheLineAligned* packed_array =
        malloc(num_elements * sizeof(struct NotCacheLineAligned));

    if (!aligned_array || !packed_array) {
        printf("Failed to allocate memory\n");
        return;
    }

    printf("\nCache-line aligned array:\n");
    for (int i = 0; i < 4; i++) {
        printf("  Element %d at %p (offset: %zu bytes)\n",
               i, (void*)&aligned_array[i],
               (uint8_t*)&aligned_array[i] - (uint8_t*)aligned_array);
    }

    printf("\nPacked array (potential false sharing):\n");
    for (int i = 0; i < 4; i++) {
        printf("  Element %d at %p (offset: %zu bytes)\n",
               i, (void*)&packed_array[i],
               (uint8_t*)&packed_array[i] - (uint8_t*)packed_array);
    }

    struct timespec start, end;
    const int iterations = 100000000;

    clock_gettime(CLOCK_MONOTONIC, &start);
    for (int iter = 0; iter < iterations; iter++) {
        for (int i = 0; i < num_elements; i++) {
            aligned_array[i].data++;
        }
    }
    clock_gettime(CLOCK_MONOTONIC, &end);
    double aligned_time = measure_time(start, end);

    clock_gettime(CLOCK_MONOTONIC, &start);
    for (int iter = 0; iter < iterations; iter++) {
        for (int i = 0; i < num_elements; i++) {
            packed_array[i].data++;
        }
    }
    clock_gettime(CLOCK_MONOTONIC, &end);
    double packed_time = measure_time(start, end);

    printf("\nResults for sequential access:\n");
    printf("  Cache-line aligned: %.6f seconds\n", aligned_time);
    printf("  Packed array:       %.6f seconds\n", packed_time);
    printf("  Difference:         %.2f%%\n",
           ((packed_time - aligned_time) / aligned_time) * 100);

    free(aligned_array);
    free(packed_array);
}

struct Mixed {
    char     c;
    double   d;
    int      i;
    float    f;
};

void test_struct_access_patterns() {
    print_separator("Struct Access Patterns");

    const int size = 1000000;
    struct Mixed* array = malloc(size * sizeof(struct Mixed));
    if (!array) {
        printf("Failed to allocate memory\n");
        return;
    }

    for (int i = 0; i < size; i++) {
        array[i].c = i & 0xFF;
        array[i].d = i * 1.5;
        array[i].i = i;
        array[i].f = i * 0.5f;
    }

    struct timespec start, end;
    volatile double sum = 0;

    clock_gettime(CLOCK_MONOTONIC, &start);
    for (int iter = 0; iter < 100; iter++) {
        for (int i = 0; i < size; i++) {
            sum += array[i].d + array[i].f;
        }
    }
    clock_gettime(CLOCK_MONOTONIC, &end);
    double sequential_time = measure_time(start, end);

    sum = 0;
    clock_gettime(CLOCK_MONOTONIC, &start);
    for (int iter = 0; iter < 100; iter++) {
        for (int i = 0; i < size; i += 16) {
            sum += array[i].d + array[i].f;
        }
    }
    clock_gettime(CLOCK_MONOTONIC, &end);
    double strided_time = measure_time(start, end);

    printf("\nStruct size: %zu bytes\n", sizeof(struct Mixed));
    printf("Struct alignment: %zu bytes\n", _Alignof(struct Mixed));

    printf("\nAccess pattern results:\n");
    printf("  Sequential access: %.3f seconds\n", sequential_time);
    printf("  Strided access:    %.3f seconds\n", strided_time);
    printf("  Speedup from stride: %.1fx\n", sequential_time / strided_time);

    free(array);
}

int main() {
    printf("CPU Data Alignment Performance Demo\n");
    printf("====================================\n");

    test_aligned_vs_unaligned();
    test_cache_line_effects();
    test_struct_access_patterns();

    print_separator("Key Performance Insights");
    printf("\n1. Unaligned access can be significantly slower\n");
    printf("2. Cache line alignment prevents false sharing\n");
    printf("3. Memory access patterns affect cache efficiency\n");
    printf("4. Proper alignment is crucial for performance\n");

    return 0;
}