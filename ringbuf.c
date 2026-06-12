#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

#define BUFFER_SIZE 8

typedef struct
{
    uint8_t buffer[BUFFER_SIZE];
    uint8_t head;
    uint8_t tail;
    uint8_t count;
} RingBuffer;

/* Initialize buffer */
void ringbuf_init(RingBuffer *rb)
{
    rb->head = 0;
    rb->tail = 0;
    rb->count = 0;
}

/* Check empty */
bool ringbuf_is_empty(const RingBuffer *rb)
{
    return (rb->count == 0);
}

/* Check full */
bool ringbuf_is_full(const RingBuffer *rb)
{
    return (rb->count == BUFFER_SIZE);
}

/* Current number of bytes */
uint8_t ringbuf_count(const RingBuffer *rb)
{
    return rb->count;
}

/*
 * Write one byte.
 * Returns 0 on success.
 * Returns -1 if buffer is full.
 */
int ringbuf_write(RingBuffer *rb, uint8_t data)
{
    if (ringbuf_is_full(rb))
    {
        return -1;
    }

    rb->buffer[rb->head] = data;

    /*
     * Faster than:
     * head = (head + 1) % BUFFER_SIZE;
     *
     * Works only when BUFFER_SIZE is power of 2.
     */
    rb->head = (rb->head + 1) & (BUFFER_SIZE - 1);

    rb->count++;

    return 0;
}

/*
 * Read one byte.
 * Returns 0 on success.
 * Returns -1 if buffer empty.
 */
int ringbuf_read(RingBuffer *rb, uint8_t *data)
{
    if (ringbuf_is_empty(rb))
    {
        return -1;
    }

    *data = rb->buffer[rb->tail];

    /*
     * Faster wrap-around using bitwise AND.
     * BUFFER_SIZE must be power of 2.
     */
    rb->tail = (rb->tail + 1) & (BUFFER_SIZE - 1);

    rb->count--;

    return 0;
}

int main(void)
{
    RingBuffer rb;
    uint8_t data;
    int i;

    ringbuf_init(&rb);

    printf("=== Ring Buffer Demo ===\n\n");

    /* Step 1 */
    uint8_t initial_data[8] =
    {
        0x41, 0x42, 0x43, 0x44,
        0x45, 0x46, 0x47, 0x48
    };

    for (i = 0; i < 8; i++)
    {
        if (ringbuf_write(&rb, initial_data[i]) == 0)
        {
            printf("[WRITE] 0x%02X -> OK (count=%u)",
                   initial_data[i],
                   ringbuf_count(&rb));

            if (ringbuf_is_full(&rb))
            {
                printf(" FULL");
            }

            printf("\n");
        }
    }

    printf("\n");

    /* Step 2 */
    if (ringbuf_write(&rb, 0x99) != 0)
    {
        printf("[WRITE] 0x99 -> FAIL (buffer full)\n");
    }

    printf("\n");

    /* Step 3 */
    for (i = 0; i < 3; i++)
    {
        if (ringbuf_read(&rb, &data) == 0)
        {
            printf("[READ ] -> 0x%02X (count=%u)\n",
                   data,
                   ringbuf_count(&rb));
        }
    }

    printf("\n");

    /* Step 4 */
    uint8_t new_data[3] = {0x49, 0x4A, 0x4B};

    for (i = 0; i < 3; i++)
    {
        if (ringbuf_write(&rb, new_data[i]) == 0)
        {
            printf("[WRITE] 0x%02X -> OK (count=%u)\n",
                   new_data[i],
                   ringbuf_count(&rb));
        }
    }

    printf("\n");

    /* Step 5 */
    while (!ringbuf_is_empty(&rb))
    {
        if (ringbuf_read(&rb, &data) == 0)
        {
            printf("[READ ] -> 0x%02X (count=%u)\n",
                   data,
                   ringbuf_count(&rb));
        }
    }

    printf("\n");

    if (ringbuf_is_empty(&rb))
    {
        printf("Buffer is EMPTY\n");
    }

    /* Step 6 */
    if (ringbuf_read(&rb, &data) != 0)
    {
        printf("[READ ] (empty) -> FAIL (buffer empty)\n");
    }

    return 0;
}
