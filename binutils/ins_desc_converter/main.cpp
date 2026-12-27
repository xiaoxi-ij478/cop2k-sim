#include <fstream>
#include <iostream>
#include <sstream>

#include <endian.h>

#include <cop2000/cop2000.hpp>
#include <opcode/opcode.hpp>

int main(int argc, char **argv)
{
    if (argc < 2) {
        std::cerr << "usage: cop2k_ins_decompiler <file.ins>" << std::endl;
        return EXIT_FAILURE;
    }

    std::ifstream ifs(argv[1]);

    if (!ifs)
        return EXIT_FAILURE;

    std::string magic_str{ "INSTURCTION & uM file for COP2000\x1a" };
    std::string magic;
    magic.resize(magic_str.size());
    ifs.read(magic.data(), magic.size());

    if (magic != magic_str)
        return EXIT_FAILURE;

    std::array<std::optional<COP2000Sim::Instruction>, COP2000Sim::OPCODE_SIZE>
    inst;

    for (auto &i : inst) {
        if (!ifs.get())
            continue;

        i = COP2000Sim::Instruction{  };
        i->mnemonic.resize(ifs.get());
        ifs.read(i->mnemonic.data(), i->mnemonic.size());
        i->byte = ifs.get();
        i->srctype = static_cast<COP2000Sim::OperandType>(ifs.get());
        i->dsttype = static_cast<COP2000Sim::OperandType>(ifs.get());
        i->desc.resize(ifs.get());
        ifs.read(i->desc.data(), i->desc.size());
    }

    for (auto &i : inst)
        for (unsigned l = 0; l < 4; l++) {
            unsigned a;
            ifs.read(reinterpret_cast<char *>(&a), 4);

            if (i)
                i->microprogram.signals.at(l) = COP2000Sim::Signal(a);
        }

    for (const auto &i : inst)
        if (i)
            std::cout << i->to_string() << std::endl;

    return 0;
}
