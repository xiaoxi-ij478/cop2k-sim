#ifndef OPCODE_PARSER_PARSER_COMMON_HPP_INCLUDED
#define OPCODE_PARSER_PARSER_COMMON_HPP_INCLUDED

#include <stdexcept>
#include <string>
#include <string_view>
#include <variant>

namespace COP2000Sim
{
namespace Opcode
{
namespace Parser
{
enum class TerminalType {
    IDENTIFIER,
    INTEGER,
    A,
    REGISTER,
    REG_MEMADDR,
    IMMED,
    MEMADDR,
    AT,
    LEFT_BRACKET,
    RIGHT_BRACKET,
    SEMICOLON,
    COMMA,
    SEOF // special type indicating EOF
};

// *INDENT-OFF*
using TerminalValType = std::variant<
    std::string, // IDENTIFIER, STRING
    unsigned long // INTEGER
>;
// *INDENT-ON*

struct ParseError : std::runtime_error {
    unsigned line_number;

    ParseError(std::string_view msg, unsigned line_number) :
        std::runtime_error::runtime_error(msg.data()),
        line_number(line_number)
    {
    }

    ParseError(const char *msg, unsigned line_number) :
        std::runtime_error::runtime_error(msg),
        line_number(line_number)
    {
    }
};

struct Terminal {
    TerminalType type;
    TerminalValType val;
    unsigned line;
};
}
}
}

#endif // OPCODE_PARSER_PARSER_COMMON_HPP_INCLUDED
