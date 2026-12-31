#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BUFFER_SIZE 5

typedef struct {
    int buffer[BUFFER_SIZE];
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

    for (int i = 0; i < 10; i++) {
        if((ring_buffer.write_index + 1) % BUFFER_SIZE == ring_buffer.read_index) {
            printf("Ring buffer is full\n");
            break;
        }

        for(int j = 0; j <2; j++) {
            ring_buffer.buffer[ring_buffer.write_index] = rand() % 100;
            ring_buffer.write_index = (ring_buffer.write_index + 1) % BUFFER_SIZE;
        }
        // ring_buffer.buffer[ring_buffer.write_index] = rand() % 100;
        // ring_buffer.write_index = (ring_buffer.write_index + 1) % BUFFER_SIZE;

        for (int j = ring_buffer.read_index; j != ring_buffer.write_index; j = (j + 1) % BUFFER_SIZE) {
            printf("%d ", ring_buffer.buffer[j]);
        }
        printf("\n");

        ring_buffer.read_index = (ring_buffer.read_index + 1) % BUFFER_SIZE;
    }

    return 0;
}