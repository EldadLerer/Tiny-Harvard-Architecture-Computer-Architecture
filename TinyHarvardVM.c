// Eldad Lerer HW4

#include <stdio.h>

#define IM_SIZE 250
#define DM_SIZE 10

// Instruction Set
#define LOAD 1
#define ADD 2
#define STORE 3
#define SUB 4
#define IN 5
#define OUT 6
#define END 7
#define JMP 8
#define SKIPZ 9

// Registers
int PC = 0; // Program Counter
int A = 0;  // Accumulator
int MAR1 = 0;
int MDR1[2];
int MAR2 = 0;
int MDR2 = 0;
int IR[2];

// Memory
int IM[IM_SIZE]; // Instruction Memory
int DM[DM_SIZE]; // Data Memory

// Initializes global variable 'RUN' to 1
int RUN = 1;

// Function declarations
void fetch_execute_cycle();
void print_state();
void print_assembly();

int main(void) {
    FILE *file = fopen("elf.txt", "r");
    if (!file) {
        printf("Error opening file.\n");
        return 1;
    }

    // Load program into Instruction Memory and print assembly
    printf("Reading Program...\n");
    printf("Printed program in assembly.\n");
    int opcode, address;
    int i = 0;
    while (fscanf(file, "%d %d", &opcode, &address) == 2) {
        IM[i++] = opcode;
        IM[i++] = address;
        print_assembly(opcode, address);
    }
    fclose(file);
    
    printf("\n");

    // Run the program
    printf("Run.\n");
    print_state();
    while (RUN) {
        fetch_execute_cycle();
        print_state();
    }
    printf("Program complete.\n");

    return 0;
}

// Function to fetch and execute instructions
void fetch_execute_cycle() {

    // Fetch
    MAR1 = PC;
    PC = PC + 2;
    MDR1[0] = IM[MAR1];
    MDR1[1] = IM[MAR1 + 1];
    IR[0] = MDR1[0];
    IR[1] = MDR1[1];

    // Execute
    switch (IR[0]) {
        case LOAD:
            printf("/* loading memory location %d to accumulator */\n", IR[1]);
            MAR2 = IR[1];
            MDR2 = DM[MAR2];
            A = MDR2;
            break;
        case ADD:
            printf("/* adding memory location %d to accumulator */\n", IR[1]);
            MAR2 = IR[1];
            MDR2 = DM[MAR2];
            A += MDR2;
            break;
        case STORE:
            printf("/* storing accumulator to memory location %d */\n", IR[1]);
            MAR2 = IR[1];
            MDR2 = A;
            DM[MAR2] = MDR2;
            break;
        case SUB:
            printf("/* subtracting memory location %d from accumulator */\n", IR[1]);
            MAR2 = IR[1];
            MDR2 = DM[MAR2];
            A -= MDR2;
            break;
        case IN:
            printf("/* input value */\n");
            scanf("%d", &A);
            break;
        case OUT:
            printf("/* outputting accumulator to screen */\n%d\n", A);
            break;
        case END:
            printf("/* ending program */\n");
            RUN = 0;
            break;
        case JMP:
            printf("/* jumping to memory location %d */\n", IR[1]);
            PC = IR[1];
            break;
        case SKIPZ:
            printf("/* checking if accumulator is 0 */\n");
            if (A == 0)
                PC += 2;
            break;
    }
}

// Function to print the state of the program
void print_state() {
    printf("PC = %d | A = %d | DM = [", PC, A);
    for (int i = 0; i < DM_SIZE; i++) {
        printf("%d", DM[i]);
        if (i != DM_SIZE - 1)
            printf(", ");
    }
    printf("]\n\n");
}

// Function to print assembly instructions
void print_assembly(int opcode, int address) {
    switch (opcode) {
        case LOAD:
            printf("LOAD %d\n", address);
            break;
        case ADD:
            printf("ADD %d\n", address);
            break;
        case STORE:
            printf("STORE %d\n", address);
            break;
        case SUB:
            printf("SUB %d\n", address);
            break;
        case IN:
            printf("IN %d\n", address);
            break;
        case OUT:
            printf("OUT %d\n", address);
            break;
        case END:
            printf("END\n");
            break;
        case JMP:
            printf("JMP %d\n", address);
            break;
        case SKIPZ:
            printf("SKIPZ %d\n", address);
            break;
    }
}
