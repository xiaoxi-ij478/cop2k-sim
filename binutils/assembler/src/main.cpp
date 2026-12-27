#include <iostream>
#include <fstream>

#include "assembler/assembler.hpp"

int main(int argc, char **argv)
{
    if (argc < 3) {
        std::cerr << "usage: " << argv[0] << " [f.asm] [i.ist]" << std::endl;
        return 1;
    }

    std::ifstream asm_ifs{ argv[1] };
    std::ifstream inst_ifs{ argv[2] };

    if (!asm_ifs || !inst_ifs)
        return 1;

    COP2000Sim::Opcode::Opcode opcode{
        COP2000Sim::Opcode::parse_instruction_file(inst_ifs)
    };
    COP2000Sim::Assembler::Assembler as{ asm_ifs, opcode };
    std::ofstream ofs{ "out.o" };
    as.parse();
    ofs << as.assemble();
}
