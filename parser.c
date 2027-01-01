#include <string.h>
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

bool verify_command(int found, int n, int max_bit)
{
    if (found < 2)
    {
        printf("Missing bit number.\n");
        return false;
    }
    else if (found > 2)
    {
        printf("Too many arguments.\n");
        return false;
    }
    else if (n < 0 || n > max_bit)
    {
        printf("Bit number must be between 0 and %d.\n", max_bit);
        return false;
    }
    else
    {
        return true;
    }
}

uint32_t set_bit(uint32_t reg, uint8_t n){
    return reg | (1u << n);
}

uint32_t clear_bit(uint32_t reg, uint8_t n){
    return reg & ~(1u << n);
}

uint32_t toggle_bit(uint32_t reg, uint8_t n)
{
    return reg ^ (1u << n);
}

uint8_t read_field3(uint32_t reg, uint8_t pos)
{
    return (uint8_t)((reg >> pos) & 0x7u);
}
uint32_t write_field3(uint32_t reg, uint8_t pos, uint8_t val)
{
    uint32_t mask = 0x7u << pos;
    reg &= ~mask;
    reg |= ((uint32_t)(val & 0x7u) << pos);
    return reg;
}
void update_field3(volatile uint32_t *reg, uint8_t pos, uint8_t val)
{
    *reg = write_field3(*reg, pos, val);
}

int main(void)
{
    char line[64];
    uint32_t reg = 0;

    while(1)
    {
        printf("> ");
        if (fgets(line, sizeof(line), stdin) == NULL)
        {
            printf("\n");
            break;
        }

        char word[16];
        char extra[2];
        int bit_number = 0; 
        int found = sscanf(line, "%15s %d %1s", word, &bit_number, extra);

        if (strchr(line, '\n') == NULL)
        {
            printf("Input too long. Please enter a shorter command.\n");
            int c;
            while ((c = getchar()) != '\n' && c != EOF) { }; // Clear the rest of the line
            continue;
        }

        if (found < 1)
        {
            printf("No command found.\n");
            continue;
        }

        if (strcmp(word, "quit") == 0)
        {
            break;
        }

        if (strcmp(word, "set") == 0)
        {
            if (!verify_command(found, bit_number, 31))
            {
                continue;
            }
            reg = set_bit(reg, bit_number);
            printf("Set bit %d. New value: 0x%08X\n", bit_number, reg);
        }
        else if (strcmp(word, "clear") == 0)
        {
            if (!verify_command(found, bit_number, 31))
            {
                continue;
            }
            reg = clear_bit(reg, bit_number);
            printf("Cleared bit %d. New value: 0x%08X\n", bit_number, reg);
        }
        else if (strcmp(word, "toggle") == 0)
        {
            if (!verify_command(found, bit_number, 31))
            {
                continue;
            }
            reg = toggle_bit(reg, bit_number);
            printf("Toggled bit %d. New value: 0x%08X\n", bit_number, reg);
        }
        else if (strcmp(word, "read") == 0)
        {
            if (!verify_command(found, bit_number, 29))
            {
                continue;
            }
            uint8_t field_value = read_field3(reg, bit_number);
            printf("Read 3-bit field at position %d: %u\n", bit_number, field_value);
        }
        else if (strcmp(word, "update") == 0)
        {
            int val = 0;
            found = sscanf(line, "%15s %d %d %1s", word, &bit_number, &val, extra);
            if (found < 3)
            {
                printf("Missing value for update command.\n");
                continue;
            }
            if (found > 3)
            {
                printf("Too many arguments for update command.\n");
                continue;
            }
            if (!verify_command(2, bit_number, 29))
            {
                continue;
            }
            if (val < 0 || val > 7)
            {
                printf("Value must be between 0 and 7.\n");
                continue;
            }
            update_field3(&reg, bit_number, val);
            printf("Updated 3-bit field at position %d to value %d. New value: 0x%08X\n", bit_number, val, reg);
        }
        else
        {
            printf("Unknown command: %s\n", word);
        }
    }
    

    return 0;


}