#ifndef PARSER_HPP_INCLUDED
#define PARSER_HPP_INCLUDED

#include <array>
#include <stack>
#include <functional>
#include <optional>
#include <vector>

#include "lex.hpp"

enum class NonTerminalType {
    S,
    PROG,
    INST,
    LABEL,
    INNERINST,
    SINST,
    GINST,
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

enum class OperandType {
    A,
    REGISTER,
    REGISTER_MEMADDR,
    IMMED,
    MEMADDR
};

enum class SpecialInstructionType {
    CONST,
    END,
    DATA,
    STRING_DATA,
    ORIGIN
};

struct InstructionOrdinal {
    unsigned pos;
};

// *INDENT-OFF*
using OperandValType = std::optional<std::variant<InstructionOrdinal, unsigned char>>;
// *INDENT-ON*

struct Operand {
    OperandType type;
    OperandValType val;
};

struct Label {
    std::string name;
    InstructionOrdinal position;
};

using GeneralInstructionOperandType = std::optional<Operand>;

struct GeneralInstruction {
    std::string mnemonic;
    std::array<GeneralInstructionOperandType, 2> operands;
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

// *INDENT-OFF*
using InstructionType = std::optional<std::variant<
    GeneralInstruction,
    SpecialInstruction
>>;

using NonTerminalValType = std::variant<
    unsigned char, // {,OR,XOR,AND,SHIFT,AND,MUL,NOT}EXPR
    InstructionType, // INNERINST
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
        std::stack<unsigned> state_stack;
        std::stack<GeneratorSymbolType> symbol_stack;
        std::vector<InstructionType> _instructions;
        std::unordered_map<std::string, InstructionOrdinal> labels;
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
        explicit Parser(Lex &lex) :
            lex(lex),
            symbol_it(lex.begin()),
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

#endif // PARSER_HPP_INCLUDED
