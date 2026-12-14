# Stack Machine: Assembler and Simulator

An assembler and a simulator for a fictional **stack machine**, written in C. The program reads a source file written in assembly language, translates it into machine code (`hexa.txt`), then runs it instruction by instruction.

It was developed as a university project (L2 Computer Architecture, Université Paris-Dauphine, 2024-2025), as a pair.

It needs a C compiler (`gcc`) and `make`, and no external library.

## Running it

```
make
./simulateur pgm.txt
```

`pgm.txt` is the assembly source file to run. The program:

1. reads the source file, one instruction per line;
2. if there is a syntax error (unknown instruction, wrong number of parameters), it reports the **line number** of the error and stops without generating any machine code;
3. otherwise, writes the machine code to `hexa.txt` (one instruction per line, three bytes, in hexadecimal);
4. runs `hexa.txt` on the simulated machine, starting with `PC = 0` and `SP = 0`.

Once started, the program asks for nothing, except the values requested by the `read` instruction.

Several example programs are provided (`fibo.txt`, `square.txt`, `test.txt`):

```
./simulateur examples/fibo.txt
```

To remove the generated files:

```
make clean      # only .o files
make fclean     # exe file also
```

## The machine

| Element | Description |
| ------- | ----------- |
| **PC** | Address of the next instruction to execute. The program starts at address 0, and each instruction takes one address. |
| **SP** | Stack pointer: the first free slot of the working stack. It is 0 when the stack is empty. |
| **Memory** | A working space of 5000 addresses, each storing a signed integer on two bytes. Part of it is used by the stack. |
| **Program** | The instructions are read from the machine code file. They are not stored in the working memory and cannot be changed during the execution. |

## Instruction set

Each instruction is coded on three bytes: the first one holds the operation code, and the other two hold the (optional) data. When an instruction has no parameter, the data bytes are zero.

| Code | Instruction | Effect |
| ---- | ----------- | ------ |
| 0 | `pop x` | Pops the top of the stack into the address `x` |
| 1 | `ipop` | Pops the top of the stack, `n`, and the value below it is stored at the address `n` |
| 2 | `push x` | Pushes the content of the address `x` |
| 3 | `ipush` | Replaces the top of the stack, `n`, by the content of the address `n` |
| 4 | `push# i` | Pushes the value `i` |
| 5 | `jmp adr` | Adds `adr` to `PC` (can be negative) |
| 6 | `jnz adr` | Pops a value; if it is not zero, adds `adr` to `PC` |
| 7 | `call adr` | Procedure call: pushes `PC`, then adds `adr` to `PC` |
| 8 | `ret` | Return from a procedure: pops `PC` |
| 9 | `read x` | Asks the user for a value and stores it at the address `x` |
| 10 | `write x` | Displays the content of the address `x` |
| 11 | `op i` | Performs the operation number `i` (see below) |
| 12 | `rnd x` | Pushes a random number between 0 and `x`-1 |
| 13 | `dup` | Duplicates the top of the stack |
| 99 | `halt` | Stops the simulation |

### Operations (`op i`)

The operations use the two values at the top of the stack. The second one from the top is the left operand, and the result replaces the two operands.

| `i` | Operation | `i` | Operation |
| --- | --------- | --- | --------- |
| 0 | equal | 8 | bitwise AND |
| 1 | not equal | 9 | bitwise NOT (one operand) |
| 2 | greater or equal | 10 | addition |
| 3 | less or equal | 11 | subtraction |
| 4 | greater than | 12 | multiplication |
| 5 | less than | 13 | integer division |
| 6 | bitwise OR | 14 | modulo |
| 7 | bitwise XOR | 15 | negation (one operand) |

The comparisons give 1 if true and 0 otherwise.

## The assembly language

- One instruction per line.
- A line is made of an optional **label**, any number of spaces or tabs, the **instruction** (in lowercase), and, if it has one, a space and the **data**.
- A label is made of letters and digits and is immediately followed by a colon (`loop:`).
- Data is written in decimal.
- A jump (`jmp`, `jnz`, `call`) can use a label instead of an offset: the assembler computes the difference between the address of the label and the current address.

### Example

This program displays the opposite of a number, until the user enters 0:

| Assembly | Machine code (`hexa.txt`) |
| -------- | ------------------------- |
| `ici: read 1000` | `09 03e8` |
| `push 1000` | `02 03e8` |
| `push# 0` | `04 0000` |
| `op 0` | `0b 0000` |
| `jnz fin` | `06 0005` |
| `push 1000` | `02 03e8` |
| `op 15` | `0b 000f` |
| `pop 1000` | `00 03e8` |
| `write 1000` | `0a 03e8` |
| `jmp ici` | `05 fff6` |
| `fin: halt` | `63 0000` |

## Code layout

| Folder / file | Content |
| ------------- | ------- |
| `Makefile` | Builds the `simulateur` executable |
| `main.c` | Entry point: reads the arguments, calls the assembler, then the simulator |
| `src/` | The assembler (parsing, labels, error reporting) and the simulator (stack machine) |
| `docs/` | The user documentation (`user.pdf`) and the developer documentation (`dev.pdf`) |
| `fibo.txt`, `square.txt`, `test.txt` | Example assembly programs |
| `hexa.txt` | Machine code generated by the assembler (rewritten at each run) |

## Authors

- Théo Zoghbi: [github.com/theozvill](https://github.com/theozvill)  
- Armand Bredon [github.com/A-r-m-a-n-d](https://github.com/A-r-m-a-n-d)