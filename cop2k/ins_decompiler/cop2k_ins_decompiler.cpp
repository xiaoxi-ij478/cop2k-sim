#include <fstream>
#include <iostream>
#include <sstream>

#include <endian.h>

#include "libopcode.hpp"

int main(int argc, char **argv)
{
    COP2K::Opcode opcode;
    std::array<COP2K::Opcode::Instruction, 64> ins;
    std::array<std::array<std::bitset<24>, 4>, 64> um;

    if (argc < 2) {
        std::cerr << "usage: cop2k_ins_decompiler <file.ins>" << std::endl;
        return EXIT_FAILURE;
    }

    std::ifstream ifs(argv[1]);

    if (!ifs)
        return EXIT_FAILURE;

    const char *magic_str = "INSTURCTION & uM file for COP2000\x1a";
    std::string magic;
    magic.resize(strlen(magic_str));
    ifs.read(magic.data(), magic.size());

    if (magic != magic_str)
        return EXIT_FAILURE;

    for (COP2K::Opcode::Instruction &i : ins) {
        if (!(i.exist = ifs.get()))
            continue;

        i.mnemonic.resize(ifs.get());
        ifs.read(i.mnemonic.data(), i.mnemonic.size());
        i.byte = ifs.get();
        i.src = static_cast<COP2K::Operand>(ifs.get());
        i.dst = static_cast<COP2K::Operand>(ifs.get());
        i.desc.resize(ifs.get());
        ifs.read(i.desc.data(), i.desc.size());
    }

    for (std::array<std::bitset<24>, 4> &u : um)
        for (std::bitset<24> &i : u) {
            std::stringstream ss;
            unsigned a;
            ifs.read(reinterpret_cast<char *>(&a), 3);
            a = le32toh(a);

            while (a) {
                ss << ((a & 1) ? "1" : "0");
                a >>= 1;
            }

            ss >> i;
            ifs.get();
        }

    for (unsigned i = 0; i < 64; i++)
        if (ins.at(i).exist)
            opcode.add(
                ins.at(i).byte,
                ins.at(i).mnemonic.c_str(),
                ins.at(i).desc.c_str(),
                ins.at(i).src,
                ins.at(i).dst,
                um.at(i)
            );

                std::ostringstream oss;

                for (const Instruction &i : instructions) {
                    if (!i.exist)
                        continue;

                    oss << i.mnemonic;

                    switch (i.src) {
                        case OperandType::NONE:
                            break;

                        case OperandType::REG_A:
                            oss << " A";
                            break;

                        case OperandType::REG:
                            oss << " R?";
                            break;

                        case OperandType::REGADDR:
                            oss << " @R?";
                            break;

                        case OperandType::IMMED:
                            oss << " #II";
                            break;

                        case OperandType::MEMADDR:
                            oss << " MM";
                            break;
                    }

                    switch (i.dst) {
                        case OperandType::NONE:
                            break;

                        case OperandType::REG_A:
                            oss << ", A";
                            break;

                        case OperandType::REG:
                            oss << ", R?";
                            break;

                        case OperandType::REGADDR:
                            oss << ", @R?";
                            break;

                        case OperandType::IMMED:
                            oss << ", #II";
                            break;

                        case OperandType::MEMADDR:
                            oss << ", MM";
                            break;
                    }

                    oss << std::format(" @ 0x{:02X}: ", i.byte);

                    if (!i.desc.empty())
                        oss << "// " << i.desc;

                    oss << std::endl;
                    unsigned a = 0;

                    for (unsigned char j = 0; j < i.signal_count; j++) {
                        std::ostringstream oss2;
#define GET_BIT(pos, name) \
    if (!i.microprogram.at(j).test(pos)) oss2 << "!" #name " "
                        GET_BIT(22, emwr);
                        GET_BIT(21, emrd);
                        GET_BIT(20, pcoe);
                        GET_BIT(19, emen);
                        GET_BIT(18, iren);
                        GET_BIT(17, eint);
                        GET_BIT(16, elp);
                        GET_BIT(15, maren);
                        GET_BIT(14, maroe);
                        GET_BIT(13, outen);
                        GET_BIT(12, sten);
                        GET_BIT(11, rrd);
                        GET_BIT(10, rwr);
                        GET_BIT(9, cn);
                        GET_BIT(8, fen);
                        GET_BIT(7, x2);
                        GET_BIT(6, x1);
                        GET_BIT(5, x0);
                        GET_BIT(4, wen);
                        GET_BIT(3, aen);
                        GET_BIT(2, s2);
                        GET_BIT(1, s1);
                        GET_BIT(0, s0);
#undef GET_BIT
                        oss << "    " << a++ << ": "
                            << oss2.str()
                            << std::endl;
                    }

                    oss << ';' << std::endl;
                }

                return oss.str();
}
