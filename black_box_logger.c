#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#define BUFFER_SIZE 10 // Small size for demonstration

typedef struct {
    int *buffer;
    int head; // Points to the next write position
    int tail; // Points to the oldest data
    int size;
    int count;
} CircularBuffer;

// --- STEP 1: Custom Raw Memory Management ---
void init_buffer(CircularBuffer *cb, int size) {
    // Using malloc to simulate raw memory allocation on a microcontroller
    cb->buffer = (int *)malloc(size * sizeof(int));
    cb->head = 0;
    cb->tail = 0;
    cb->size = size;
    cb->count = 0;
}

// --- STEP 2: Lock-Free Write (Pointer Arithmetic) ---
void write_data(CircularBuffer *cb, int data) {
    // Manual pointer-style arithmetic for wrap-around
    cb->buffer[cb->head] = data;
    cb->head = (cb->head + 1) % cb->size;

    if (cb->count < cb->size) {
        cb->count++;
    } else {
        // If full, tail moves with head (overwriting oldest)
        cb->tail = (cb->tail + 1) % cb->size;
    }
}

// --- STEP 3: Reading the Data ---
void print_buffer(CircularBuffer *cb) {
    printf("Current 'Black Box' State (Oldest -> Newest): ");
    for (int i = 0; i < cb->count; i++) {
        int index = (cb->tail + i) % cb->size;
        printf("[%d] ", cb->buffer[index]);
    }
    printf("\n");
}

int main() {
    CircularBuffer flight_logger;
    init_buffer(&flight_logger, BUFFER_SIZE);

    printf("Starting High-Throughput Data Logger...\n");
    printf("Capacity: %d data points\n\n", BUFFER_SIZE);

    // Simulate 15 data points coming in (Buffer is only 10)
    for (int i = 1; i <= 15; i++) {
        printf("Logging Data Point: %d\n", i * 10);
        write_data(&flight_logger, i * 10);
        
        if (i % 5 == 0) {
            print_buffer(&flight_logger);
            printf("----------------------------------\n");
        }
    }

    free(flight_logger.buffer);
    return 0;
}