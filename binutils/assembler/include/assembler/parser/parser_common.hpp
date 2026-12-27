#ifndef ASSEMBLER_PARSER_PARSER_COMMON_HPP_INCLUDED
#define ASSEMBLER_PARSER_PARSER_COMMON_HPP_INCLUDED

#include <stdexcept>
#include <string>
#include <string_view>
#include <variant>

namespace COP2000Sim
{
namespace Assembler
{
namespace Parser
{
enum class TerminalType {
    IDENTIFIER,
    INTEGER,
    A,
    EQU,
    R0,
    R1,
    R2,
    R3,
    AT_R0,
    AT_R1,
    AT_R2,
    AT_R3,
    DB,
    ORG,
    END,
    HASH,
    COLON,
    COMMA,
    EXCLAMATION,
    ASTERISK,
    SOLIDUS,
    PLUS,
    CIRCUMFLEX,
    AMPERSAND,
    VERTICAL_BAR,
    LESS_THAN,
    GREATER_THAN,
    PERCENT,
    LEFT_PAREN,
    RIGHT_PAREN,
    DASH,
    DOLLAR,
    STRING,
    NEWLINE, // new line is significant here!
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

#endif // ASSEMBLER_PARSER_PARSER_COMMON_HPP_INCLUDED
