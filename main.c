//main loop initilising argument count and argument vector
int main(int argc, const char* argv[])
{
    // Load the arguments and set up here, making sure a program name and image(binary snapshot of program) are provided
    if (argc < 2)
    {
       printf("lc3 [image-file1] ...\n");
       exit(2);
    }

    for (int j = 1; j < argc; ++j)
    {
        // if you read the file and it does not have needed info:
        if (!read_image(argv[j]))
        {
            printf("failed to load image: %s\n", argv[j]);
            exit(1);
        }
    }

    // initialise a zero flag as one should be set at any time
    reg[conditional_flag] = zero_flag;

    // start the position of the PC
    enum { PC_START = 0x3000 };
    reg[PC_register] = PC_START;




    
    // starting while loop until running stops being 0
    int running = 1;
    while (running)
    {
    uint16_t instruction = mem_read(reg[PC_register]++); 
    uint16_t opcode = instruction >> 12;

    // list of opp codes
    switch (opcode)
        {
            case OP_ADD:
                // Destination register
                uint16_t register_0 = (instruction >> 9) & 0x7;
                // first operand
                uint16_t register_1 = (instruction >> 6) & 0x7;
                // for immediate mode
                uint16_t immediate_flag = (instruction >> 5) & 0x1;

                if (immediate_flag)
                {
                    uint16_t imm5 = sign_extend(instruction & 0x1F, 5);
                    register[register_0] = register[register_1] + imm5;
                }

                else
                {
                    uint16_t register_2 = instruction & 0x7;
                    register[register_0] = register[register_1] + register[register_2];
                }

                update_flags(register_0);
                break;
            case OP_AND:
                
                break;
            case OP_NOT:
                
                break;
            case OP_BR:
                
                break;
            case OP_JMP:
                
                break;
            case OP_JSR:
                
                break;
            case OP_LD:
                
                break;
            case OP_LDI:
               
                break;
            case OP_LDR:
                
                break;
            case OP_LEA:
                
                break;
            case OP_ST:
                
                break;
            case OP_STI:
               
                break;
            case OP_STR:
               
                break;
            case OP_TRAP:
                
                break;
            case OP_RES:
            case OP_RTI:
            default:
                @{BAD OPCODE}
                break;
        }
    }
    @{Shutdown}
}

