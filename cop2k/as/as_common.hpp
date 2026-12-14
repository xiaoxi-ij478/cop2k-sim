#ifndef AS_COMMON_HPP_INCLUDED
#define AS_COMMON_HPP_INCLUDED

#include <istream>
#include <iterator>
#include <list>
#include <set>
#include <stdexcept>
#include <string>
#include <variant>

enum class SymbolType {
    UNDEFINED,
    IDENTIFIER,
    INTEGER,
    A,
    EQU,
    R0,
    R1,
    R2,
    R3,
    R4,
    AT_R0,
    AT_R1,
    AT_R2,
    AT_R3,
    DB,
    ORG,
    END,
    IF,
    ELSE,
    ENDIF,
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

using SymbolValType =
    std::variant<std::string /* id */, unsigned long /* integer */>;

struct Symbol {
    SymbolType type;
    SymbolValType val;
    unsigned line;

    Symbol(SymbolType type, const SymbolValType &val, unsigned line) :
        type(type), val(val), line(line)
    {
    }
};

struct ParseError : std::runtime_error {
    unsigned line_number;

    ParseError(const std::string &msg, unsigned line_number) :
        std::runtime_error::runtime_error(msg),
        line_number(line_number)
    {
    }

    ParseError(const char *msg, unsigned line_number) :
        std::runtime_error::runtime_error(msg),
        line_number(line_number)
    {
    }
};

class Lex
{
        enum class State {
            BEGIN,
            ID, // [a-zA-Z_][a-zA-Z0-9_.]...
            NUMBER_UNKBASE, // [0-9a-fA-Fboh]+
            // NUMBER_HEX, // [0-9][0-9a-fA-F]*h
            // NUMBER_OCT, // [0-7]+o
            // NUMBER_DEC, // [0-9]+
            // NUMBER_BIN, // [01]+b
            COMMENT,
            AT, // @r[0-4]
            AT_R,
            STRING,
            ERROR
        };

        struct _IteratorEndHelper {};

        // an iterator that automatically let lex to read the next symbol
        // when storage is exhausted
        struct _IteratorHelper {
            Lex &lex;
            std::list<Symbol>::const_iterator it;

            explicit _IteratorHelper(Lex &lex) : lex(lex), it()
            {
                lex.next_symbol();
                it = lex.symbols().cbegin();
            }

            _IteratorHelper &operator++()
            {
                if (std::next(it) == lex.symbols().cend())
                    lex.next_symbol();

                it++;
                return *this;
            }

            _IteratorHelper operator++(int)
            {
                _IteratorHelper t(*this);
                operator++();
                return t;
            }

            _IteratorHelper &operator--()
            {
                if (it != lex.symbols().cbegin())
                    it--;

                return *this;
            }

            _IteratorHelper operator--(int)
            {
                _IteratorHelper t(*this);
                operator--();
                return t;
            }

            const Symbol &operator*()
            {
                return *it;
            }

            bool operator==(const _IteratorEndHelper &)
            {
                return lex.stop_requested();
            }

            bool operator!=(const _IteratorEndHelper &)
            {
                return !lex.stop_requested();
            }
        };

        State state;
        std::string buffer;
        std::list<Symbol> _symbols;
        std::set<unsigned> _error_lines;
        std::istream &in_file;
        unsigned _current_line;
        char current_char;
        bool has_new_symbol;
        bool _stop_requested;

        void state_switch();
        void end_proc();

    public:
        using iterator = _IteratorHelper;

        Lex(std::istream &is) :
            state(State::BEGIN),
            buffer(),
            _symbols(),
            _error_lines(),
            in_file(is),
            _current_line(1),
            current_char(),
            has_new_symbol(false),
            _stop_requested(false)
        {}

        const std::list<Symbol> &symbols() const
        {
            return _symbols;
        }

        unsigned current_line() const
        {
            return _current_line;
        }

        const std::set<unsigned> &error_lines() const
        {
            return _error_lines;
        }

        bool stop_requested() const
        {
            return _stop_requested;
        }

        void stop_requested(bool val)
        {
            _stop_requested = val;
        }

        _IteratorHelper begin()
        {
            return _IteratorHelper(*this);
        }

        _IteratorEndHelper end()
        {
            return _IteratorEndHelper();
        }

        bool next_symbol();
};

#endif // AS_COMMON_HPP_INCLUDED
