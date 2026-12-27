#include <string>
#include <type_traits>
#include <iostream>

#include "assembler/assembler.hpp"

namespace COP2000Sim::Assembler
{
std::string Assembler::assemble()
{
    std::string buffer(256, 0);
    unsigned char pos = 0;
    bool stop = false;

    for (const auto &inst : parser.instructions()) {
        if (stop)
            break;

        // *INDENT-OFF*
        std::visit(
            [this, &buffer, &pos, &stop]<typename T>(const T &v) {
                if constexpr(std::is_same_v<T, GeneralInstruction>) {
                    const auto &i = opcode.at(v.mnemonic, v.src.type, v.dst.type);
                    buffer.at(pos++) = i.byte;
                    switch (v.src.type) {
                        case OperandType::REGISTER:
                        case OperandType::REGISTER_MEMADDR:
                            buffer.at(pos - 1) |= *v.src.val;
                            break;
                        default:
                            break;
                    }
                    switch (v.dst.type) {
                        case OperandType::REGISTER:
                        case OperandType::REGISTER_MEMADDR:
                            buffer.at(pos - 1) |= *v.dst.val;
                            break;
                        default:
                            break;
                    }
                    switch (v.src.type) {
                        case OperandType::IMMED:
                        case OperandType::MEMADDR:
                            buffer.at(pos++) = *v.src.val;
                            break;
                        default:
                            break;
                    }
                    switch (v.dst.type) {
                        case OperandType::IMMED:
                        case OperandType::MEMADDR:
                            buffer.at(pos++) = *v.dst.val;
                            break;
                        default:
                            break;
                    }
                } else if constexpr(std::is_same_v<T, SpecialInstruction>)
                    switch (v.type) {
                        case SpecialInstructionType::END:
                            stop = true;
                            break;
                        case SpecialInstructionType::DATA: {
                                std::string d{ std::get<std::string>(std::move(v.val)) };
                                buffer.replace(pos, pos + d.size(), d);
                                pos += d.size();
                            }
                            break;
                        case SpecialInstructionType::ORIGIN:
                            pos = std::get<unsigned char>(std::move(v.val));
                            break;
                        default:
                            break;
                    }
            },
            inst
        );
        // *INDENT-ON*
    }

    return buffer;
}
}
