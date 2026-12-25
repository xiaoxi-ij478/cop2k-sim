#ifndef COMMON_HPP_INCLUDED
#define COMMON_HPP_INCLUDED

#include <stdexcept>
#include <string>
#include <variant>

namespace COP2000Sim
{
namespace Opcode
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

#endif // COMMON_HPP_INCLUDED
