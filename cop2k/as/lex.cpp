#include <algorithm>
#include <array>
#include <cctype>
#include <cstdlib>
#include <iostream>
#include <iterator>
#include <fstream>
#include <utility>
#include <stdexcept>

#include "as_common.hpp"

struct _AllSymbolType {
    std::string symbol;
    SymbolType type;
};

static const _AllSymbolType all_fixed_symbols[]  = {
    { "equ",   SymbolType::EQU          },
    { "end",   SymbolType::END          },
    { "if",    SymbolType::IF           },
    { "else",  SymbolType::ELSE         },
    { "endif", SymbolType::ENDIF        },
    { "db",    SymbolType::DB           },
    { "org",   SymbolType::ORG          },
    { "a",     SymbolType::A            },
    { "r0",    SymbolType::R0           },
    { "r1",    SymbolType::R1           },
    { "r2",    SymbolType::R2           },
    { "r3",    SymbolType::R3           },
    { "@r0",   SymbolType::AT_R0        },
    { "@r1",   SymbolType::AT_R1        },
    { "@r2",   SymbolType::AT_R2        },
    { "@r3",   SymbolType::AT_R3        },
    { "#",     SymbolType::HASH         },
    { ":",     SymbolType::COLON        },
    { ",",     SymbolType::COMMA        },
    { "!",     SymbolType::EXCLAMATION  },
    { "*",     SymbolType::ASTERISK     },
    { "/",     SymbolType::SOLIDUS      },
    { "+",     SymbolType::PLUS         },
    { "^",     SymbolType::CIRCUMFLEX   },
    { "&",     SymbolType::AMPERSAND    },
    { "|",     SymbolType::VERTICAL_BAR },
    { "<",     SymbolType::LESS_THAN    },
    { ">",     SymbolType::GREATER_THAN },
    { "%",     SymbolType::PERCENT      },
    { "(",     SymbolType::LEFT_PAREN   },
    { ")",     SymbolType::RIGHT_PAREN  },
    { "-",     SymbolType::DASH         },
    { "$",     SymbolType::DOLLAR       },
    { "\n",    SymbolType::NEWLINE      }
};

static inline bool is_idbeginchar(int i)
{
    return isalpha(i) || i == '_';
}

static inline bool is_idcontchar(int i)
{
    return isalnum(i) || i == '_';
}

void Lex::state_switch()
{
    switch (state) {
        case State::BEGIN:
            if (isspace(current_char)) {
                if (current_char == '\n') {
                    buffer.push_back(current_char);
                    end_proc();
                }

                break;
            }

            if (is_idbeginchar(current_char)) {
                state = State::ID;
                buffer.push_back(current_char);
                break;
            }

            if (isdigit(current_char)) {
                state = State::NUMBER_UNKBASE;
                buffer.push_back(current_char);
                break;
            }

            switch (current_char) {
                case '#':
                case ':':
                case ',':
                case '!':
                case '*':
                case '/':
                case '+':
                case '^':
                case '&':
                case '|':
                case '<':
                case '>':
                case '%':
                case '(':
                case ')':
                case '-':
                case '$':
                    buffer.push_back(current_char);
                    end_proc();
                    break;

                case ';':
                    state = State::COMMENT;
                    break;

                case '@':
                    state = State::AT;
                    break;

                case '"':
                case '\'':
                    buffer.push_back(current_char);
                    state = State::STRING;
                    break;

                default:
                    state = State::ERROR;
                    break;
            }

            break;

        case State::ID:
            if (is_idcontchar(current_char)) {
                buffer.push_back(current_char);
                break;
            }

            in_file.unget();
            end_proc();
            break;

        case State::NUMBER_UNKBASE:

            // we just accept as many accepted characters as possible
            // and detect base at the end
            if (
                isxdigit(current_char) ||
                tolower(current_char) == 'h' ||
                // tolower(current_char) == 'b' || // included in isxdigit
                tolower(current_char) == 'o'
            ) {
                buffer.push_back(current_char);
                break;
            }

            if (!ispunct(current_char) && !isspace(current_char)) {
                state = State::ERROR;
                break;
            }

            in_file.unget();

            switch (tolower(buffer.back())) {
                case 'h':
                    buffer.pop_back();

                    if (std::all_of(buffer.cbegin(), buffer.cend(), isxdigit)) {
                        buffer.insert(0, "0x");
                        end_proc();

                    } else
                        state = State::ERROR;

                    break;

                case 'b':
                    buffer.pop_back();
                    // *INDENT-OFF*
                    if (
                        std::all_of(
                            buffer.cbegin(),
                            buffer.cend(),
                            [](char i) {
                                return i == '0' || i == '1';
                            }
                        )
                    ) {
                        buffer.insert(0, "0b");
                        end_proc();
                    } else
                    // *INDENT-ON*
                        state = State::ERROR;
                    break;

                case 'o':
                    buffer.pop_back();
                    // *INDENT-OFF*
                    if (
                        std::all_of(
                            buffer.cbegin(),
                            buffer.cend(),
                            [](char i) {
                                return i >= '0' && i <= '7';
                            }
                        )
                    ) {
                        buffer.insert(0, "0");
                        end_proc();
                    } else
                    // *INDENT-ON*
                        state = State::ERROR;
                    break;

                default:
                    if (std::all_of(buffer.cbegin(), buffer.cend(), isdigit))
                        end_proc();

                    else
                        state = State::ERROR;

                    break;
            }

            break;

        case State::COMMENT:
            if (current_char == '\n') {
                in_file.unget();
                end_proc();
            }

            break;

        case State::AT:
            buffer.push_back(current_char);

            if (tolower(current_char) == 'r')
                state = State::AT_R;

            else
                state = State::ERROR;

            break;

        case State::AT_R:
            buffer.push_back(current_char);

            if (current_char >= '0' && current_char <= '4')
                end_proc();

            else
                state = State::ERROR;

            break;

        case State::STRING:
            if (current_char == buffer.front())
                end_proc();

            else
                buffer.push_back(current_char);

            break;

        case State::ERROR:
            if (!ispunct(current_char) && !isspace(current_char))
                break;

            _symbols.emplace_back(SymbolType::UNDEFINED, SymbolValType(), _current_line);
            _error_lines.insert(_current_line);
            state = State::BEGIN;
            buffer.clear();
            in_file.unget();
            break;
    }
}

void Lex::end_proc()
{
    std::string b;
    std::transform(buffer.cbegin(), buffer.cend(), std::back_inserter(b), tolower);
    bool is_keyword = false;

    if (buffer.empty())
        goto out;

    has_new_symbol = true;

    if (isdigit(buffer.front())) {
        _symbols.emplace_back(
            SymbolType::INTEGER,
            strtoul(buffer.c_str(), nullptr, 0),
            _current_line
        );

    } else if (buffer.front() == '\'' || buffer.front() == '"') {
        buffer.erase(buffer.cbegin());
        _symbols.emplace_back(SymbolType::STRING, buffer, _current_line);

    } else {
        for (const _AllSymbolType &i : all_fixed_symbols) {
            if (i.symbol != b)
                continue;

            is_keyword = true;
            _symbols.emplace_back(i.type, SymbolValType(), _current_line);

            if (b == "\n") // let NEWLINE be the last token of a line
                _current_line++;

            if (b == "end")
                _stop_requested = true;
        }

        if (!is_keyword)
            _symbols.emplace_back(SymbolType::IDENTIFIER, buffer, _current_line);
    }

out:
    buffer.clear();
    state = State::BEGIN;
}

bool Lex::next_symbol()
{
    while (!has_new_symbol) {
        if (_stop_requested)
            // early stop lexing
            return false;

        if (!in_file.get(current_char)) {
            // EOF
            end_proc();
            _stop_requested = true;
            return false;
        }

        if (iscntrl(current_char) && !isspace(current_char))
            // deny control char
            continue;

        state_switch();
    }

    has_new_symbol = false;
    return true;
}

int main(int argc, char *argv[])
{
    std::ifstream ifs(argv[1]);
    Lex lex(ifs);

    unsigned last_line = 1;

    for (const Symbol &i : lex) {
        if (i.line != last_line) {
            last_line = i.line;
            std::cout << std::endl;
        }

        if (i.type == SymbolType::UNDEFINED) {
            std::cout << "LexicalError,";
            continue;
        }

        std::cout << "<" << static_cast<unsigned>(i.type) << ",";

        switch (i.type) {
            case SymbolType::INTEGER:
                std::cout << std::get<unsigned long>(i.val);
                break;

            case SymbolType::IDENTIFIER:
            case SymbolType::STRING:
                std::cout << std::get<std::string>(i.val);
                break;

            default:
                std::cout << "-";
                break;
        }

        std::cout << ">,";
    }

    std::cout << std::endl;

    if (!lex.error_lines().empty())
        std::cout << "LexicalError(s) on line(s) ";

    for (unsigned i : lex.error_lines())
        std::cout << i << ",";

    std::cout << std::endl;
}
