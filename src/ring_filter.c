#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int buffer[4];
    int write_index;
    int read_index;
} RingBuffer;

RingBuffer ring_buffer;

void ring_buffer_init(RingBuffer* rb) {
    rb->write_index = 0;
    rb->read_index = 0;
}

int main() {
    srand((unsigned)time(NULL));
    ring_buffer_init(&ring_buffer);

    for (int i = 0; i < 20; i++) {
        ring_buffer.buffer[ring_buffer.write_index] = rand() % 100;
        ring_buffer.write_index = (ring_buffer.write_index + 1) % 4;
        for (int j = 0; j < 4; j++) {
            printf("%d ", ring_buffer.buffer[j]);
        }
        printf("\n");
    }

    return 0;
}