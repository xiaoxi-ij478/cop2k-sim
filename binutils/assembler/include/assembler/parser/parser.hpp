#ifndef ASSEMBLER_PARSER_PARSER_HPP_INCLUDED
#define ASSEMBLER_PARSER_PARSER_HPP_INCLUDED

#include <array>
#include <stack>
#include <unordered_map>
#include <vector>

#include <opcode/opcode.hpp>

#include "assembler/parser/lex.hpp"
#include "assembler/common.hpp"

namespace COP2000Sim
{
namespace Assembler
{
namespace Parser
{
enum class NonTerminalType {
    S,
    PROG,
    INST,
    LABEL,
    INNERINST,
    SINST,
    GINST,
    DATA,
    OPER,
    EXPR,
    OREXPR,
    XOREXPR,
    ANDEXPR,
    SHIFTEXPR,
    ADDEXPR,
    MULEXPR,
    NOTEXPR
};

// *INDENT-OFF*
using NonTerminalValType = std::variant<
    unsigned char, // {,OR,XOR,AND,SHIFT,AND,MUL,NOT}EXPR
    std::optional<InstructionType>, // INNERINST
    std::string, // DATA
    Label, // LABEL
    GeneralInstruction, // GINST
    SpecialInstruction, // SINST
    Operand // OPER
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
        Opcode::Opcode &opcode;
        unsigned current_addr; // this is NOT unsigned char to detect overflow
        std::stack<unsigned> state_stack;
        std::stack<GeneratorSymbolType> symbol_stack;
        std::vector<InstructionType> _instructions;
        std::unordered_map<std::string, unsigned char> labels;
        std::unordered_map<std::string, unsigned char> consts;
        std::unordered_map<std::string, std::vector<unsigned>> unbound_label_list;

#include "action_cb.inl"

        // utilities
        void error(const std::string &msg)
        {
            throw ParseError{ msg, lex.current_line() };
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
        explicit Parser(Lex &lex, Opcode::Opcode &opcode) :
            lex(lex),
            symbol_it(lex.begin()),
            opcode(opcode),
            current_addr(),
            state_stack(),
            symbol_stack(),
            _instructions(),
            labels(),
            consts(),
            unbound_label_list()
        {
        }

        const decltype(_instructions) &instructions() const {
            return _instructions;
        }

        void parse();
};
}
}
}

#endif // ASSEMBLER_PARSER_PARSER_HPP_INCLUDED
