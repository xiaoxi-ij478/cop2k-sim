#include <iostream>

#include "opcode/parser/parser.hpp"
#include "opcode/opcode.hpp"

namespace COP2000Sim::Opcode
{
static void validate_instruction(const Instruction &instruction)
{
    if (
        instruction.mnemonic == "DB" ||
        instruction.mnemonic == "ORG" ||
        instruction.mnemonic == "END"
    )
        throw MalformedInstructionError{ "special instruction cannot be defined" };

    if (
        instruction.mnemonic == "_FATCH_" &&
        instruction.byte != 0
    )
        throw MalformedInstructionError{ "_FATCH_ instruction must be at 0x0" };

    if (
        instruction.mnemonic == "_INT_" &&
        instruction.byte != 0xB8
    )
        throw MalformedInstructionError{ "_INT_ instruction must be at 0xB8" };

    if (
        (
            instruction.srctype == OperandType::REGISTER ||
            instruction.srctype == OperandType::REGISTER_MEMADDR
        ) && (
            instruction.dsttype == OperandType::REGISTER ||
            instruction.dsttype == OperandType::REGISTER_MEMADDR
        )
    )
        throw MalformedInstructionError{ "at most one of the operands can use register" };

    if (instruction.byte & 3)
        throw MalformedInstructionError{
        "instruction byte must be aligned to 4-bit boundary"
    };

    bool jc = false, jz = false;

    for (const auto &i : instruction.attributes) {
        if (i == "jump_if_carry")
            jc = true;

        else if (i == "jump_if_zero")
            jz = true;
    }

    if (jc && jz)
        throw MalformedInstructionError{
        "do not specify jump_if_carry and jump_if_zero at the same time"
    };

    if (jc) {
        bool has_elp = false;

        for (const auto &i : instruction.microprogram.signals) {
            if (!i.elp()) {
                has_elp = true;
                break;
            }
        }

        if (!has_elp)
            std::cerr
                    << "warning: instruction labeled jump on carry, but ELP is not set"
                    << std::endl;

        if ((instruction.byte >> 2 & 3) != 0)
            throw MalformedInstructionError{
            "to ensure jump on carry, instruction's byte must be \"xxxxxx00RR\""
        };

    } else if (jz) {
        bool has_elp = false;

        for (const auto &i : instruction.microprogram.signals) {
            if (!i.elp()) {
                has_elp = true;
                break;
            }
        }

        if (!has_elp)
            std::cerr
                    << "warning: instruction labeled jump on zero, but ELP is not set"
                    << std::endl;

        if ((instruction.byte >> 2 & 3) != 1)
            throw MalformedInstructionError{
            "to ensure jump on zero, instruction's byte must be \"xxxxxx01RR\""
        };

    } else {
        bool has_elp = false;

        for (const auto &i : instruction.microprogram.signals) {
            if (!i.elp()) {
                has_elp = true;
                break;
            }
        }

        if (has_elp && (instruction.byte >> 3 & 1) != 1)
            throw MalformedInstructionError{
            "to ensure jump unconditionally, instruction's byte must be \"xxxxxx1xRR\""
        };
    }
}

void Opcode::insert(const Instruction &instruction)
{
    if (_instructions.at(instruction.byte >> 2))
        throw InstructionExistsError{ instruction.mnemonic, instruction.byte };

    validate_instruction(instruction);

    _instructions.at(instruction.byte >> 2) = instruction;
}

void Opcode::insert(Instruction &&instruction)
{
    if (_instructions.at(instruction.byte >> 2))
        throw InstructionExistsError{ instruction.mnemonic, instruction.byte };

    validate_instruction(instruction);

    _instructions.at(instruction.byte >> 2) = std::move(instruction);
}

void Opcode::emplace(
    uint8_t byte,
    std::string_view mnemonic,
    std::string_view desc,
    OperandType srctype,
    OperandType dsttype,
    const std::vector<std::string> &attributes,
    const MicroProgram& microprogram
)
{
    insert(
    Instruction{
        byte,
        std::string{ mnemonic },
        std::string{ desc },
        srctype,
        dsttype,
        attributes,
        microprogram
    }
    );
}

void Opcode::erase(uint8_t byte)
{
    if (_instructions.at(byte >> 2))
        _instructions.at(byte >> 2)->reset();
}

void Opcode::erase(
    std::string_view mnemonic,
    OperandType srctype,
    OperandType dsttype
)
{
    for (auto &i : _instructions)
        if (
            i &&
            i->mnemonic == mnemonic &&
            i->srctype == srctype &&
            i->dsttype == dsttype
        )
            i->reset();
}

const Instruction &Opcode::at(
    std::string_view mnemonic,
    OperandType srctype,
    OperandType dsttype
)
{
    for (const auto &i : _instructions)
        if (
            i &&
            i->mnemonic == mnemonic &&
            i->srctype == srctype &&
            i->dsttype == dsttype
        )
            return *i;

    throw InstructionNotFoundError(mnemonic);
}

const Instruction &Opcode::at(uint8_t byte)
{
    if (_instructions.at(byte >> 2))
        return *_instructions.at(byte >> 2);

    throw InstructionNotFoundError(byte);
}

void Opcode::clear()
{
    for (auto &i : _instructions)
        i->reset();
}

#ifndef WITHOUT_INSTRUCTION_PARSER
Opcode parse_instruction_file(std::istream &is)
{
    Opcode opcode;
    Parser::Lex lex(is);
    Parser::Parser parser(lex, opcode);
    parser.parse();
    return opcode;
}

#endif // WITHOUT_INSTRUCTION_PARSER
}
