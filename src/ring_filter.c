#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BUFFER_SIZE 9 /* 1 slot is wasted, real capacity = 4 */

typedef struct {
    int buffer[BUFFER_SIZE];
    int write_index;
    int read_index;
} RingBuffer;

/* Initialize buffer */
void ring_buffer_init(RingBuffer* rb) {
    rb->write_index = 0;
    rb->read_index = 0;
}

/* Check if full */
int ring_buffer_is_full(RingBuffer* rb) { return ((rb->write_index + 1) % BUFFER_SIZE) == rb->read_index; }

/* Check if empty */
int ring_buffer_is_empty(RingBuffer* rb) { return rb->write_index == rb->read_index; }

/* Write one value. Return 1 on success, 0 if full */
int ring_buffer_write(RingBuffer* rb, int value) {
    if (ring_buffer_is_full(rb)) {
        return 0;
    }
    rb->buffer[rb->write_index] = value;
    rb->write_index = (rb->write_index + 1) % BUFFER_SIZE;
    return 1;
}

/* Read one value. Return 1 on success, 0 if empty */
int ring_buffer_read(RingBuffer* rb, int* out_value) {
    if (ring_buffer_is_empty(rb)) {
        return 0;
    }
    *out_value = rb->buffer[rb->read_index];
    rb->read_index = (rb->read_index + 1) % BUFFER_SIZE;
    return 1;
}

/* Print valid data from oldest to newest */
void ring_buffer_print(RingBuffer* rb) {
    printf("Current data (oldest -> newest): ");
    for (int i = rb->read_index; i != rb->write_index; i = (i + 1) % BUFFER_SIZE) {
        printf("%d ", rb->buffer[i]);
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

        value = 100 + (rand() % 21 - 10);      // 基线100，噪声 ±10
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

        /* Sum valid samples and count them */
        total = 0;
        count = 0;
        for (int j = rb.read_index; j != rb.write_index; j = (j + 1) % BUFFER_SIZE) {
            total += rb.buffer[j];
            count++;
        }

        average = total / count; /* divide by actual valid count */

        /* Print window data */
        for (int k = rb.read_index; k != rb.write_index; k = (k + 1) % BUFFER_SIZE) {
            printf("%d ", rb.buffer[k]);
        }
        printf(" Average: %d\n", average);
    }

    return 0;
}