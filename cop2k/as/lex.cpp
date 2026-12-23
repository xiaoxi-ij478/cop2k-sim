#include <algorithm>
#include <array>
#include <cctype>
#include <cstdlib>
#include <iostream>
#include <iterator>
#include <fstream>
#include <utility>
#include <stdexcept>

#include "lex.hpp"

struct _AllSymbolType {
    std::string symbol;
    TerminalType type;
};

static const _AllSymbolType all_fixed_symbols[] {
    { "equ",   TerminalType::EQU          },
    { "end",   TerminalType::END          },
    { "if",    TerminalType::IF           },
    { "else",  TerminalType::ELSE         },
    { "endif", TerminalType::ENDIF        },
    { "db",    TerminalType::DB           },
    { "org",   TerminalType::ORG          },
    { "a",     TerminalType::A            },
    { "r0",    TerminalType::R0           },
    { "r1",    TerminalType::R1           },
    { "r2",    TerminalType::R2           },
    { "r3",    TerminalType::R3           },
    { "@r0",   TerminalType::AT_R0        },
    { "@r1",   TerminalType::AT_R1        },
    { "@r2",   TerminalType::AT_R2        },
    { "@r3",   TerminalType::AT_R3        },
    { "#",     TerminalType::HASH         },
    { ":",     TerminalType::COLON        },
    { ",",     TerminalType::COMMA        },
    { "!",     TerminalType::EXCLAMATION  },
    { "*",     TerminalType::ASTERISK     },
    { "/",     TerminalType::SOLIDUS      },
    { "+",     TerminalType::PLUS         },
    { "^",     TerminalType::CIRCUMFLEX   },
    { "&",     TerminalType::AMPERSAND    },
    { "|",     TerminalType::VERTICAL_BAR },
    { "<",     TerminalType::LESS_THAN    },
    { ">",     TerminalType::GREATER_THAN },
    { "%",     TerminalType::PERCENT      },
    { "(",     TerminalType::LEFT_PAREN   },
    { ")",     TerminalType::RIGHT_PAREN  },
    { "-",     TerminalType::DASH         },
    { "$",     TerminalType::DOLLAR       },
    { "\n",    TerminalType::NEWLINE      }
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
            throw ParseError("unexpected characters", _current_line);
//            if (!ispunct(current_char) && !isspace(current_char))
//                break;
//
//            _error_lines.insert(_current_line);
//            state = State::BEGIN;
//            buffer.clear();
//            in_file.unget();
//            break;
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
        _symbols.push_back(
            Terminal{ TerminalType::INTEGER, strtoul(buffer.c_str(), nullptr, 0), _current_line }
        );

    } else if (buffer.front() == '\'' || buffer.front() == '"') {
        buffer.erase(buffer.cbegin());
        _symbols.push_back(Terminal{ TerminalType::STRING, buffer, _current_line });

    } else {
        for (const _AllSymbolType &i : all_fixed_symbols) {
            if (i.symbol != b)
                continue;

            is_keyword = true;
            _symbols.push_back(Terminal{ i.type, TerminalValType{  }, _current_line });

            if (b == "\n") // let NEWLINE be the last token of a line
                _current_line++;

            if (b == "end")
                _stop_requested = true;
        }

        if (!is_keyword)
            _symbols.push_back(
                Terminal{ TerminalType::IDENTIFIER, buffer, _current_line }
            );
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
            // ensure at least one symbol if EOF is all
            _symbols.push_back(Terminal{ TerminalType::SEOF, "", _current_line });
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
