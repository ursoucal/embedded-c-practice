#include <stdint.h>
#include <stdio.h>

// A ring buffer: a fixed array that wraps around. No malloc.
// One slot always stays empty, so 8 slots hold at most 7 bytes.
#define RB_SIZE 8u

typedef struct
{
    uint8_t data[RB_SIZE];
    volatile uint32_t head;   // index of the next slot to write (only rb_put changes it)
    volatile uint32_t tail;   // index of the next slot to read  (only rb_get changes it)
} ring_buffer_t;

// Return 1 if there is nothing to read, otherwise 0.
uint8_t rb_is_empty(const ring_buffer_t *rb)
{
    return rb->head == rb->tail;
}

// Return 1 if there is no room for another byte, otherwise 0.
uint8_t rb_is_full(const ring_buffer_t *rb)
{
    return (rb->head + 1u) % RB_SIZE == rb->tail;
}

// Add byte to the buffer and return 1.
// If the buffer is full, change nothing and return 0.
uint8_t rb_put(ring_buffer_t *rb, uint8_t byte)
{
    if (rb_is_full(rb)) return 0;
    rb->data[rb->head] = byte;
    rb->head = (rb->head + 1u) % RB_SIZE;
    return 1;
}

// Take the oldest byte out, store it in *out and return 1.
// If the buffer is empty, change nothing and return 0.
uint8_t rb_get(ring_buffer_t *rb, uint8_t *out)
{
    if (rb_is_empty(rb)) return 0;
    *out = rb->data[rb->tail];
    rb->tail = (rb->tail + 1u) % RB_SIZE;
    return 1;
}


// ---- Tests: no need to change anything below ----

static int failures = 0;

static void check(const char *name, uint32_t got, uint32_t expected)
{
    int ok = (got == expected);
    if (!ok) failures++;
    printf("%s  %-22s got %u, expected %u\n",
           ok ? "PASS" : "FAIL", name, (unsigned)got, (unsigned)expected);
}

int main(void)
{
    ring_buffer_t rb = {0};
    uint8_t out = 99;
    uint32_t good;

    check("starts empty",         rb_is_empty(&rb),   1);
    check("starts not full",      rb_is_full(&rb),    0);
    check("get when empty",       rb_get(&rb, &out),  0);
    check("out not changed",      out,                99);

    check("put one byte",         rb_put(&rb, 42),    1);
    check("not empty now",        rb_is_empty(&rb),   0);
    check("get it back",          rb_get(&rb, &out),  1);
    check("it is 42",             out,                42);
    check("empty again",          rb_is_empty(&rb),   1);

    good = 0;
    for (uint8_t i = 1; i <= 7; i++) good += rb_put(&rb, i);
    check("7 bytes fit",          good,               7);
    check("full now",             rb_is_full(&rb),    1);
    check("put when full",        rb_put(&rb, 200),   0);

    good = 0;
    for (uint8_t i = 1; i <= 7; i++) good += (rb_get(&rb, &out) && out == i);
    check("come out in order",    good,               7);
    check("empty at the end",     rb_is_empty(&rb),   1);

    // 2 in, 2 out, many times: the indexes must wrap around.
    good = 0;
    for (uint32_t i = 0; i < 100; i++)
    {
        rb_put(&rb, (uint8_t)i);
        rb_put(&rb, (uint8_t)(i + 100));
        good += (rb_get(&rb, &out) && out == (uint8_t)i);
        good += (rb_get(&rb, &out) && out == (uint8_t)(i + 100));
    }
    check("wraps around",         good,               200);
    check("indexes in range",     rb.head < RB_SIZE && rb.tail < RB_SIZE && good == 200, 1);

    printf("\n%d failed\n", failures);
    return failures != 0;
}
