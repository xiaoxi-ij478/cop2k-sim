#ifndef OPCODE_PARSER_PARSER_HPP_INCLUDED
#define OPCODE_PARSER_PARSER_HPP_INCLUDED

#include <stack>
#include <functional>

#include "opcode/parser/lex.hpp"
#include "opcode/opcode.hpp"

namespace COP2000Sim
{
namespace Opcode
{
namespace Parser
{
enum class NonTerminalType {
    S,
    INSTS,
    INST,
    INSTDESC,
    OPER,
    PROPERTIES,
    PROPERTY,
    MICROPROGS,
    MICROPROG,
    SIGNALS,
    SIGNAL
};

struct MicroProgramItem {
    unsigned char offset;
    Signal microprogram;
};

struct InstructionDescription {
    uint8_t byte;
    std::string mnemonic;
    std::string desc;
    OperandType srctype, dsttype;
    std::vector<std::string> attributes;
};

// *INDENT-OFF*
using NonTerminalValType = std::variant<
    std::string, // SIGNAL, PROPERTY
    Signal, // SIGNALS
    std::vector<std::string>, // PROPERTIES
    OperandType, // OPER
    MicroProgramItem, // MICROPROG
    MicroProgram, // MICROPROGS
    InstructionDescription, // INSTDESC
    Instruction // INST
>;
// *INDENT-ON*

struct NonTerminal {
    NonTerminalType type;
    NonTerminalValType val;
};

enum class ActionType {
    SHIFT,
    REDUCTION,
    ACCEPT,
    ERROR
};

using GeneratorSymbolType = std::variant<NonTerminal, Terminal>;

struct Parser;
struct Generator {
    NonTerminalType target_sym;
    std::vector<std::variant<NonTerminalType, TerminalType>> components;
    NonTerminal(Parser::* action_func)(const std::vector<GeneratorSymbolType> &);
};

using ActionDataType = std::variant<unsigned, Generator>;

struct Action {
    ActionType action;
    ActionDataType action_data;
};

class Parser
{
        Lex &lex;
        Lex::iterator symbol_it;
        Opcode &opcode;
        std::stack<unsigned> state_stack;
        std::stack<GeneratorSymbolType> symbol_stack;

#include "action_cb.inl"

        // utilities
        void error(std::string_view msg)
        {
            throw ParseError{ msg.data(), lex.current_line() };
        }

        void take_next()
        {
            symbol_it++;
        }

        const Terminal &current_symbol()
        {
            return *symbol_it;
        }

    public:
        explicit Parser(Lex &lex, Opcode &opcode) :
            lex(lex),
            symbol_it(lex.begin()),
            opcode(opcode),
            state_stack(),
            symbol_stack()
        {
        }

        void parse();
};
}
}
}

#endif // OPCODE_PARSER_PARSER_HPP_INCLUDED
