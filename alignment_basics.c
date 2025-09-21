#include <stdio.h>
#include <stddef.h>
#include <stdint.h>

void print_separator(const char* title) {
    printf("\n========== %s ==========\n", title);
}

void show_basic_alignments() {
    print_separator("Basic Type Alignments");

    printf("sizeof(char):     %zu bytes, alignment: %zu\n", sizeof(char), _Alignof(char));
    printf("sizeof(short):    %zu bytes, alignment: %zu\n", sizeof(short), _Alignof(short));
    printf("sizeof(int):      %zu bytes, alignment: %zu\n", sizeof(int), _Alignof(int));
    printf("sizeof(long):     %zu bytes, alignment: %zu\n", sizeof(long), _Alignof(long));
    printf("sizeof(float):    %zu bytes, alignment: %zu\n", sizeof(float), _Alignof(float));
    printf("sizeof(double):   %zu bytes, alignment: %zu\n", sizeof(double), _Alignof(double));
    printf("sizeof(void*):    %zu bytes, alignment: %zu\n", sizeof(void*), _Alignof(void*));
}

struct BadOrder {
    char   a;    // 1 byte
    double b;    // 8 bytes (requires 8-byte alignment)
    char   c;    // 1 byte
    int    d;    // 4 bytes (requires 4-byte alignment)
    char   e;    // 1 byte
};

struct GoodOrder {
    double b;    // 8 bytes (8-byte aligned)
    int    d;    // 4 bytes (4-byte aligned)
    char   a;    // 1 byte
    char   c;    // 1 byte
    char   e;    // 1 byte
};

void show_struct_padding() {
    print_separator("Struct Padding Demo");

    struct BadOrder bad;
    struct GoodOrder good;

    printf("\nBadOrder struct (inefficient field ordering):\n");
    printf("  Total size: %zu bytes\n", sizeof(struct BadOrder));
    printf("  Field offsets:\n");
    printf("    char   a: offset %zu\n", offsetof(struct BadOrder, a));
    printf("    double b: offset %zu (7 bytes padding before)\n", offsetof(struct BadOrder, b));
    printf("    char   c: offset %zu\n", offsetof(struct BadOrder, c));
    printf("    int    d: offset %zu (3 bytes padding before)\n", offsetof(struct BadOrder, d));
    printf("    char   e: offset %zu\n", offsetof(struct BadOrder, e));

    printf("\nGoodOrder struct (efficient field ordering):\n");
    printf("  Total size: %zu bytes (saved %zu bytes!)\n",
           sizeof(struct GoodOrder),
           sizeof(struct BadOrder) - sizeof(struct GoodOrder));
    printf("  Field offsets:\n");
    printf("    double b: offset %zu\n", offsetof(struct GoodOrder, b));
    printf("    int    d: offset %zu\n", offsetof(struct GoodOrder, d));
    printf("    char   a: offset %zu\n", offsetof(struct GoodOrder, a));
    printf("    char   c: offset %zu\n", offsetof(struct GoodOrder, c));
    printf("    char   e: offset %zu\n", offsetof(struct GoodOrder, e));
}

void visualize_memory_layout() {
    print_separator("Visual Memory Layout");

    struct BadOrder bad = {.a = 'A', .b = 123.456, .c = 'C', .d = 42, .e = 'E'};

    printf("\nBadOrder memory layout (32 bytes total):\n");
    printf("Offset:  0    1    2    3    4    5    6    7    8    9   10   11   12   13   14   15\n");
    printf("Data:   [A] [PAD][PAD][PAD][PAD][PAD][PAD][PAD][--------0double b (8 bytes)----------]\n");
    printf("\n");
    printf("Offset: 16   17   18   19   20   21   22   23   24   25   26   27   28   29   30   31\n");
    printf("Data:   [C] [PAD][PAD][PAD] [---int d (4)---]   [E] [PAD][PAD][PAD][PAD][PAD][PAD][PAD]\n");

    printf("\nGoodOrder memory layout (16 bytes total):\n");
    printf("Offset:  0    1    2    3    4    5    6    7    8    9   10   11   12   13   14   15\n");
    printf("Data:   [------double b (8 bytes)-------][---int d (4)---][A] [C] [E] [PAD]\n");
}

struct AlignmentExample {
    char     c1;
    uint16_t s1;
    char     c2;
    uint32_t i1;
    char     c3;
    uint64_t l1;
};

void show_addresses() {
    print_separator("Actual Memory Addresses");

    struct AlignmentExample ex = {0};

    printf("\nStructure at address: %p\n", (void*)&ex);
    printf("Field addresses and alignments:\n");

    uintptr_t base = (uintptr_t)&ex;

    printf("  c1 (char):     %p (offset: %2zu, aligned to %zu)\n",
           (void*)&ex.c1, (uintptr_t)&ex.c1 - base, (uintptr_t)&ex.c1 % 8);
    printf("  s1 (uint16_t): %p (offset: %2zu, aligned to %zu)\n",
           (void*)&ex.s1, (uintptr_t)&ex.s1 - base, (uintptr_t)&ex.s1 % 8);
    printf("  c2 (char):     %p (offset: %2zu, aligned to %zu)\n",
           (void*)&ex.c2, (uintptr_t)&ex.c2 - base, (uintptr_t)&ex.c2 % 8);
    printf("  i1 (uint32_t): %p (offset: %2zu, aligned to %zu)\n",
           (void*)&ex.i1, (uintptr_t)&ex.i1 - base, (uintptr_t)&ex.i1 % 8);
    printf("  c3 (char):     %p (offset: %2zu, aligned to %zu)\n",
           (void*)&ex.c3, (uintptr_t)&ex.c3 - base, (uintptr_t)&ex.c3 % 8);
    printf("  l1 (uint64_t): %p (offset: %2zu, aligned to %zu)\n",
           (void*)&ex.l1, (uintptr_t)&ex.l1 - base, (uintptr_t)&ex.l1 % 8);

    printf("\nTotal structure size: %zu bytes\n", sizeof(struct AlignmentExample));
}

int main() {
    printf("CPU Data Alignment Basics Demo\n");
    printf("===============================\n");

    show_basic_alignments();
    show_struct_padding();
    visualize_memory_layout();
    show_addresses();

    print_separator("Key Takeaways");
    printf("\n1. Each data type has a natural alignment requirement\n");
    printf("2. Compilers add padding to maintain alignment\n");
    printf("3. Field ordering affects total struct size\n");
    printf("4. Proper alignment improves CPU memory access efficiency\n");

    return 0;
}