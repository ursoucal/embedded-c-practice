# Embedded C Practice

Small C programs I wrote while learning embedded programming.

- `parser.c`: command-line tool that changes bits in a simulated 32-bit register
- `ring.c`: fixed-size ring buffer with no malloc
- `fields.c`: reading and writing 3-bit register fields
- `bits.c`: setting, clearing, toggling and testing bits

## Run the parser
    gcc -Wall -Wextra parser.c -o parser

Commands: `set 5`, `clear 5`, `toggle 5`, `read 8`, `update 8 3`, `quit`

I used AI as a tutor: it wrote the tests and starter outlines for the
exercises and reviewed my code. I wrote the functions and the parser.