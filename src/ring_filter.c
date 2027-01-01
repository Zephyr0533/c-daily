#include <stdio.h>

#define BUFFER_SIZE 5  /* 1 slot is wasted, real capacity = 4 */

typedef struct {
    int buffer[BUFFER_SIZE];
    int write_index;
    int read_index;
} RingBuffer;

/* Initialize buffer */
void ring_buffer_init(RingBuffer *rb) {
    rb->write_index = 0;
    rb->read_index = 0;
}

/* Check if full */
int ring_buffer_is_full(RingBuffer *rb) {
    return ((rb->write_index + 1) % BUFFER_SIZE) == rb->read_index;
}

/* Check if empty */
int ring_buffer_is_empty(RingBuffer *rb) {
    return rb->write_index == rb->read_index;
}

/* Write one value. Return 1 on success, 0 if full */
int ring_buffer_write(RingBuffer *rb, int value) {
    if (ring_buffer_is_full(rb)) {
        return 0;
    }
    rb->buffer[rb->write_index] = value;
    rb->write_index = (rb->write_index + 1) % BUFFER_SIZE;
    return 1;
}

/* Read one value. Return 1 on success, 0 if empty */
int ring_buffer_read(RingBuffer *rb, int *out_value) {
    if (ring_buffer_is_empty(rb)) {
        return 0;
    }
    *out_value = rb->buffer[rb->read_index];
    rb->read_index = (rb->read_index + 1) % BUFFER_SIZE;
    return 1;
}

/* Print valid data from oldest to newest */
void ring_buffer_print(RingBuffer *rb) {
    printf("Current data (oldest -> newest): ");
    for (int i = rb->read_index; i != rb->write_index; i = (i + 1) % BUFFER_SIZE) {
        printf("%d ", rb->buffer[i]);
    }
    printf("\n");
}

int main(void) {
    RingBuffer rb;
    ring_buffer_init(&rb);

    /* 1. Write 4 values (capacity is 4) */
    printf("--- Write 10, 20, 30, 40 ---\n");
    for (int v = 10; v <= 40; v += 10) {
        if (ring_buffer_write(&rb, v)) {
            printf("Write %d OK\n", v);
        } else {
            printf("Write %d FAILED (full)\n", v);
        }
    }
    ring_buffer_print(&rb);

    /* 2. Try to write when full */
    printf("\n--- Try to write 50 when full ---\n");
    if (!ring_buffer_write(&rb, 50)) {
        printf("Write 50 FAILED (full)\n");
    }

    /* 3. Read 1 value to free one slot */
    printf("\n--- Read one value ---\n");
    int val = 0;
    if (ring_buffer_read(&rb, &val)) {
        printf("Read value: %d\n", val);
    }
    ring_buffer_print(&rb);

    /* 4. Write 50 again (should succeed now) */
    printf("\n--- Write 50 again ---\n");
    if (ring_buffer_write(&rb, 50)) {
        printf("Write 50 OK\n");
    }
    ring_buffer_print(&rb);

    /* 5. Read all remaining values */
    printf("\n--- Read all remaining values ---\n");
    while (ring_buffer_read(&rb, &val)) {
        printf("Read value: %d\n", val);
    }

    /* 6. Try to read when empty */
    printf("\n--- Try to read when empty ---\n");
    if (!ring_buffer_read(&rb, &val)) {
        printf("Read FAILED (empty)\n");
    }

    return 0;
}