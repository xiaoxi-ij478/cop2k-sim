#ifndef OPCODE_OPCODE_HPP_INCLUDED
#define OPCODE_OPCODE_HPP_INCLUDED

#include <optional>
#include <stdexcept>
#include <string_view>

#include <cop2000/cop2000.hpp>

namespace COP2000Sim
{
namespace Opcode
{
struct InstructionExistsError : std::runtime_error {
    std::string mnemonic;
    uint8_t byte;

    InstructionExistsError(std::string_view mnemonic, uint8_t byte) :
        std::runtime_error::runtime_error("instruction already defined"),
        mnemonic(mnemonic),
        byte(byte)
    {
    }
};

struct InstructionNotFoundError : std::runtime_error {
    std::string mnemonic;
    uint8_t byte;

    explicit InstructionNotFoundError(std::string_view mnemonic) :
        std::runtime_error::runtime_error("instruction not found"),
        mnemonic(mnemonic),
        byte(0)
    {
    }

    explicit InstructionNotFoundError(uint8_t byte) :
        std::runtime_error::runtime_error("instruction not found"),
        mnemonic(),
        byte(byte)
    {
    }
};

struct MalformedInstructionError : std::runtime_error {
    explicit MalformedInstructionError(const char *msg) :
        std::runtime_error::runtime_error(msg)
    {
    }
};

class Opcode
{
        std::array<std::optional<Instruction>, OPCODE_SIZE> _instructions;

    public:
        Opcode() : _instructions()
        {
        }

        void insert(const Instruction &instruction);
        void insert(Instruction &&instruction);
        void emplace(
            uint8_t byte,
            std::string_view mnemonic,
            std::string_view desc,
            OperandType srctype,
            OperandType dsttype,
            const std::vector<std::string> &attributes,
            const MicroProgram &microprogram
        );
        void erase(uint8_t byte);
        void erase(
            std::string_view mnemonic,
            OperandType srctype,
            OperandType dsttype
        );
        const Instruction &at(
            std::string_view mnemonic,
            OperandType srctype,
            OperandType dsttype
        );
        const Instruction &at(uint8_t byte);
        void clear();

        const decltype(_instructions) &instructions() const
        {
            return _instructions;
        }
};

#ifndef WITHOUT_INSTRUCTION_PARSER
Opcode parse_instruction_file(std::istream &is);
#endif // WITHOUT_INSTRUCTION_PARSER
}
}

#endif // OPCODE_OPCODE_HPP_INCLUDED
