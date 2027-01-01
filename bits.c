#include <stdint.h>
#include <stdio.h>

// Return reg with bit n set to 1.
uint32_t set_bit(uint32_t reg, uint8_t n)
{
    return reg | (1u << n);
}

// Return reg with bit n cleared to 0.
uint32_t clear_bit(uint32_t reg, uint8_t n)
{
    return reg & ~(1u << n);
}

// Return reg with bit n flipped.
uint32_t toggle_bit(uint32_t reg, uint8_t n)
{
    return reg ^ (1u << n);
}

// Return 1 if bit n is set, otherwise 0.
uint8_t test_bit(uint32_t reg, uint8_t n)
{
    return (reg >> n) & 1u;
}

// ---- Tests: no need to change anything below ----

static int failures = 0;

static void check(const char *name, uint32_t got, uint32_t expected)
{
    int ok = (got == expected);
    if (!ok) failures++;
    printf("%s  %-22s got 0x%08X, expected 0x%08X\n",
           ok ? "PASS" : "FAIL", name, (unsigned)got, (unsigned)expected);
}

int main(void)
{
    check("set bit 0",         set_bit(0x00000000u, 0),     0x00000001u);
    check("set bit 5",         set_bit(0x00000001u, 5),     0x00000021u);
    check("set bit 31",        set_bit(0x00000000u, 31),    0x80000000u);
    check("set already set",   set_bit(0x00000020u, 5),     0x00000020u);

    check("clear bit 0",       clear_bit(0xFFFFFFFFu, 0),   0xFFFFFFFEu);
    check("clear bit 5",       clear_bit(0xFFFFFFFFu, 5),   0xFFFFFFDFu);
    check("clear bit 31",      clear_bit(0xFFFFFFFFu, 31),  0x7FFFFFFFu);
    check("clear already 0",   clear_bit(0x00000001u, 5),   0x00000001u);

    check("toggle bit 0 on",   toggle_bit(0x00000000u, 0),  0x00000001u);
    check("toggle bit 5 off",  toggle_bit(0x00000021u, 5),  0x00000001u);
    check("toggle bit 31 on",  toggle_bit(0x00000001u, 31), 0x80000001u);

    check("test bit 0 is 1",   test_bit(0x00000001u, 0),    1u);
    check("test bit 5 is 0",   test_bit(0xFFFFFFDFu, 5),    0u);
    check("test bit 5 is 1",   test_bit(0x00000020u, 5),    1u);
    check("test bit 31 is 1",  test_bit(0x80000000u, 31),   1u);

    printf("\n%d failed\n", failures);
    return failures != 0;
}
