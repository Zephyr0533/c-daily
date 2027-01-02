#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BUFFER_SIZE 5

typedef struct {
    int buffer[BUFFER_SIZE];
    int write_index;
    int read_index;
} RingBuffer;

void ring_buffer_init(RingBuffer* rb) {
    rb->write_index = 0;
    rb->read_index = 0;
}

int ring_buffer_is_full(RingBuffer* rb) { return ((rb->write_index + 1) % BUFFER_SIZE) == rb->read_index; }

int ring_buffer_is_empty(RingBuffer* rb) { return rb->write_index == rb->read_index; }

int ring_buffer_write(RingBuffer* rb, int value) {
    if (ring_buffer_is_full(rb)) {
        return 0;
    }
    rb->buffer[rb->write_index] = value;
    rb->write_index = (rb->write_index + 1) % BUFFER_SIZE;
    return 1;
}

int ring_buffer_read(RingBuffer* rb, int* out_value) {
    if (ring_buffer_is_empty(rb)) {
        return 0;
    }
    *out_value = rb->buffer[rb->read_index];
    rb->read_index = (rb->read_index + 1) % BUFFER_SIZE;
    return 1;
}

void ring_buffer_print(RingBuffer* rb) {
    printf("Current data (oldest -> newest): ");
    for (int i = rb->read_index; i != rb->write_index; i = (i + 1) % BUFFER_SIZE) {
        printf("%3d ", rb->buffer[i]);
    }
    printf("\n");
}

int main(void) {
    RingBuffer rb;
    int total, average, count;
    int value = 0;

    ring_buffer_init(&rb);
    srand((unsigned int)time(NULL));

    for (int i = 0; i < 100; i++) {
        // value = rand() % 100;

        value = 100 + (rand() % 21 - 15);      // 基线100，噪声 ±10
        if (i == 10 || i == 30) value += 200;  // 人为尖峰干扰

        /* Sliding window: if full, drop the oldest sample first */
        // if (ring_buffer_is_full(&rb)) {
        //     int dummy;
        //     ring_buffer_read(&rb, &dummy);
        // }
        if (ring_buffer_is_full(&rb)) {
            rb.read_index = (rb.read_index + 1) % BUFFER_SIZE;
        }
        ring_buffer_write(&rb, value);

        total = 0;
        count = 0;
        for (int j = rb.read_index; j != rb.write_index; j = (j + 1) % BUFFER_SIZE) {
            total += rb.buffer[j];
            count++;
        }

        average = total / count;

        for (int k = rb.read_index; k != rb.write_index; k = (k + 1) % BUFFER_SIZE) {
            printf("%3d ", rb.buffer[k]);
        }
        printf(" Average: %3d\n", average);
    }

    return 0;
}