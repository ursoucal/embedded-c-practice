#include <stdint.h>
#include <stdio.h>

// A 3-bit field holds a value from 0 to 7.
// pos is the position of the field's lowest bit (0 to 29).

// Return the value (0 to 7) of the 3-bit field at pos.
uint8_t read_field3(uint32_t reg, uint8_t pos)
{
    return (uint8_t)((reg >> pos) & 0x7u);
}

// Return reg with the 3-bit field at pos replaced by val.
// All other bits must stay the same, even if val is bigger than 7
// (in that case, use only the low 3 bits of val).
uint32_t write_field3(uint32_t reg, uint8_t pos, uint8_t val)
{
    uint32_t mask = 0x7u << pos;
    reg &= ~mask;
    reg |= ((uint32_t)(val & 0x7u) << pos);
    return reg;
}

// Same as write_field3, but change the register that reg points to.
// Read *reg once and write *reg once.
void update_field3(volatile uint32_t *reg, uint8_t pos, uint8_t val)
{
    *reg = write_field3(*reg, pos, val);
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
    check("read pos 0",         read_field3(0x00000005u, 0),      5u);
    check("read pos 4",         read_field3(0xFFFFFFAFu, 4),      2u);
    check("read pos 29",        read_field3(0xC0000000u, 29),     6u);

    check("write into zeros",   write_field3(0x00000000u, 4, 5),  0x00000050u);
    check("write over old",     write_field3(0x00000070u, 4, 2),  0x00000020u);
    check("write keeps others", write_field3(0xFFFFFFFFu, 4, 0),  0xFFFFFF8Fu);
    check("write pos 29",       write_field3(0x00000001u, 29, 7), 0xE0000001u);
    check("write val too big",  write_field3(0x00000000u, 4, 15), 0x00000070u);

    volatile uint32_t fake_reg = 0xFFFFFFFFu;
    update_field3(&fake_reg, 8, 3);
    check("update register",    fake_reg,                         0xFFFFFBFFu);
    update_field3(&fake_reg, 8, 4);
    check("update again",       fake_reg,                         0xFFFFFCFFu);

    printf("\n%d failed\n", failures);
    return failures != 0;
}
