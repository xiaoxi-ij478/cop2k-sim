#ifndef ASSEMBLER_COMMON_HPP_INCLUDED
#define ASSEMBLER_COMMON_HPP_INCLUDED

#include <array>
#include <optional>
#include <string>
#include <variant>

#include <cop2000/cop2000.hpp>

namespace COP2000Sim
{
namespace Assembler
{
enum class SpecialInstructionType {
    CONST,
    END,
    DATA,
    STRING_DATA,
    ORIGIN
};

using OperandValType = std::optional<unsigned char>;

struct Operand {
    OperandType type;
    OperandValType val;
};

struct Label {
    std::string name;
    unsigned char position;
};

struct GeneralInstruction {
    std::string mnemonic;
    Operand src, dst;
};

struct ConstDefinition {
    std::string name;
    unsigned char val;
};

// *INDENT-OFF*
using SpecialInstructionValType = std::variant<
    unsigned char, // DATA, ORIGIN
    ConstDefinition, // CONST
    std::string // STRING_DATA
>;
// *INDENT-ON*

struct SpecialInstruction {
    SpecialInstructionType type;
    SpecialInstructionValType val;
};

using InstructionType = std::variant<GeneralInstruction, SpecialInstruction>;
}
}

#endif // ASSEMBLER_COMMON_HPP_INCLUDED
