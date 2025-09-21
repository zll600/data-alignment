#include <stdio.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

void print_separator(const char* title) {
    printf("\n========== %s ==========\n", title);
}

struct NormalStruct {
    char     flag;      // 1 byte
    double   value;     // 8 bytes
    char     status;    // 1 byte
    int      count;     // 4 bytes
    char     type;      // 1 byte
};

#pragma pack(push, 1)
struct PackedStruct {
    char     flag;      // 1 byte
    double   value;     // 8 bytes
    char     status;    // 1 byte
    int      count;     // 4 bytes
    char     type;      // 1 byte
};
#pragma pack(pop)

struct OptimizedStruct {
    double   value;     // 8 bytes
    int      count;     // 4 bytes
    char     flag;      // 1 byte
    char     status;    // 1 byte
    char     type;      // 1 byte
};

void compare_struct_sizes() {
    print_separator("Struct Packing Comparison");

    printf("\nNormal struct (with padding):\n");
    printf("  Size: %zu bytes\n", sizeof(struct NormalStruct));
    printf("  Alignment: %zu bytes\n", _Alignof(struct NormalStruct));
    printf("  Field offsets:\n");
    printf("    flag:   %2zu\n", offsetof(struct NormalStruct, flag));
    printf("    value:  %2zu (7 bytes padding before)\n", offsetof(struct NormalStruct, value));
    printf("    status: %2zu\n", offsetof(struct NormalStruct, status));
    printf("    count:  %2zu (3 bytes padding before)\n", offsetof(struct NormalStruct, count));
    printf("    type:   %2zu\n", offsetof(struct NormalStruct, type));

    printf("\nPacked struct (#pragma pack(1)):\n");
    printf("  Size: %zu bytes (saved %zu bytes!)\n",
           sizeof(struct PackedStruct),
           sizeof(struct NormalStruct) - sizeof(struct PackedStruct));
    printf("  Alignment: %zu byte\n", _Alignof(struct PackedStruct));
    printf("  Field offsets:\n");
    printf("    flag:   %2zu\n", offsetof(struct PackedStruct, flag));
    printf("    value:  %2zu (no padding)\n", offsetof(struct PackedStruct, value));
    printf("    status: %2zu\n", offsetof(struct PackedStruct, status));
    printf("    count:  %2zu (no padding)\n", offsetof(struct PackedStruct, count));
    printf("    type:   %2zu\n", offsetof(struct PackedStruct, type));

    printf("\nOptimized struct (reordered fields):\n");
    printf("  Size: %zu bytes (saved %zu bytes!)\n",
           sizeof(struct OptimizedStruct),
           sizeof(struct NormalStruct) - sizeof(struct OptimizedStruct));
    printf("  Alignment: %zu bytes\n", _Alignof(struct OptimizedStruct));
    printf("  Field offsets:\n");
    printf("    value:  %2zu\n", offsetof(struct OptimizedStruct, value));
    printf("    count:  %2zu\n", offsetof(struct OptimizedStruct, count));
    printf("    flag:   %2zu\n", offsetof(struct OptimizedStruct, flag));
    printf("    status: %2zu\n", offsetof(struct OptimizedStruct, status));
    printf("    type:   %2zu\n", offsetof(struct OptimizedStruct, type));
}

struct __attribute__((packed)) GccPackedStruct {
    char     flag;
    double   value;
    char     status;
    int      count;
    char     type;
};

struct __attribute__((aligned(16))) AlignedStruct {
    int      data;
    char     flag;
};

struct __attribute__((packed, aligned(4))) PackedAligned {
    char     a;
    short    b;
    char     c;
};

void show_attributes() {
    print_separator("GCC/Clang Attributes");

    printf("\n__attribute__((packed)):\n");
    printf("  Size: %zu bytes\n", sizeof(struct GccPackedStruct));
    printf("  Alignment: %zu byte\n", _Alignof(struct GccPackedStruct));

    printf("\n__attribute__((aligned(16))):\n");
    printf("  Size: %zu bytes\n", sizeof(struct AlignedStruct));
    printf("  Alignment: %zu bytes (forced to 16)\n", _Alignof(struct AlignedStruct));

    printf("\n__attribute__((packed, aligned(4))):\n");
    printf("  Size: %zu bytes (packed)\n", sizeof(struct PackedAligned));
    printf("  Alignment: %zu bytes (but aligned to 4)\n", _Alignof(struct PackedAligned));
}

void memory_usage_example() {
    print_separator("Memory Usage in Arrays");

    const int array_size = 1000;

    size_t normal_total = array_size * sizeof(struct NormalStruct);
    size_t packed_total = array_size * sizeof(struct PackedStruct);
    size_t optimized_total = array_size * sizeof(struct OptimizedStruct);

    printf("\nMemory usage for %d elements:\n", array_size);
    printf("  Normal struct array:    %6zu bytes\n", normal_total);
    printf("  Packed struct array:    %6zu bytes (saved %zu bytes)\n",
           packed_total, normal_total - packed_total);
    printf("  Optimized struct array: %6zu bytes (saved %zu bytes)\n",
           optimized_total, normal_total - optimized_total);

    float packed_savings = ((float)(normal_total - packed_total) / normal_total) * 100;
    float optimized_savings = ((float)(normal_total - optimized_total) / normal_total) * 100;

    printf("\nMemory savings:\n");
    printf("  Packed:    %.1f%% less memory\n", packed_savings);
    printf("  Optimized: %.1f%% less memory\n", optimized_savings);
}

#pragma pack(push, 2)
struct Pack2 {
    char  c;    // 1 byte
    int   i;    // 4 bytes
    char  d;    // 1 byte
};
#pragma pack(pop)

#pragma pack(push, 4)
struct Pack4 {
    char  c;    // 1 byte
    int   i;    // 4 bytes
    char  d;    // 1 byte
};
#pragma pack(pop)

void different_pack_values() {
    print_separator("Different Pack Values");

    printf("\n#pragma pack(2):\n");
    printf("  Size: %zu bytes\n", sizeof(struct Pack2));
    printf("  Offsets: c=%zu, i=%zu, d=%zu\n",
           offsetof(struct Pack2, c),
           offsetof(struct Pack2, i),
           offsetof(struct Pack2, d));

    printf("\n#pragma pack(4):\n");
    printf("  Size: %zu bytes\n", sizeof(struct Pack4));
    printf("  Offsets: c=%zu, i=%zu, d=%zu\n",
           offsetof(struct Pack4, c),
           offsetof(struct Pack4, i),
           offsetof(struct Pack4, d));

    printf("\nDefault packing:\n");
    struct { char c; int i; char d; } default_pack;
    printf("  Size: %zu bytes\n", sizeof(default_pack));
}

void practical_example() {
    print_separator("Practical Example: Network Protocol");

    #pragma pack(push, 1)
    struct NetworkPacket {
        uint8_t  version;
        uint8_t  type;
        uint16_t length;
        uint32_t sequence;
        uint64_t timestamp;
        uint8_t  data[8];
    };
    #pragma pack(pop)

    printf("\nNetwork packet structure (must match wire format):\n");
    printf("  Size: %zu bytes (exactly as on wire)\n", sizeof(struct NetworkPacket));
    printf("  No padding between fields\n");

    struct NetworkPacket packet;
    printf("\nField addresses are contiguous:\n");
    printf("  version:   %p\n", (void*)&packet.version);
    printf("  type:      %p (+1 byte)\n", (void*)&packet.type);
    printf("  length:    %p (+2 bytes)\n", (void*)&packet.length);
    printf("  sequence:  %p (+4 bytes)\n", (void*)&packet.sequence);
    printf("  timestamp: %p (+8 bytes)\n", (void*)&packet.timestamp);
    printf("  data:      %p (+16 bytes)\n", (void*)&packet.data);
}

int main() {
    printf("CPU Data Alignment Packing Techniques\n");
    printf("======================================\n");

    compare_struct_sizes();
    show_attributes();
    memory_usage_example();
    different_pack_values();
    practical_example();

    print_separator("Key Points");
    printf("\n1. #pragma pack reduces memory but may hurt performance\n");
    printf("2. Field reordering can save memory without packing\n");
    printf("3. Packed structs are essential for network/file formats\n");
    printf("4. Consider trade-offs: memory vs performance\n");

    return 0;
}