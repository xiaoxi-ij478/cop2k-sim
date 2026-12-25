#include <algorithm>
#include <cctype>
#include <unordered_map>

#include "lex.hpp"

static const std::unordered_map<std::string, TerminalType> all_fixed_symbols{
    { "equ",   TerminalType::EQU          },
    { "end",   TerminalType::END          },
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
                    save_char();
                    end_proc();
                }

                break;
            }

            if (is_idbeginchar(current_char)) {
                state = State::ID;
                save_char();
                break;
            }

            if (isdigit(current_char)) {
                state = State::NUMBER_UNKBASE;
                save_char();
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
                    save_char();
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
                    save_char();
                    state = State::STRING;
                    break;

                default:
                    state = State::ERROR;
                    break;
            }

            break;

        case State::ID:
            if (is_idcontchar(current_char)) {
                save_char();
                break;
            }

            put_back_char();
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
                save_char();
                break;
            }

            if (!ispunct(current_char) && !isspace(current_char)) {
                state = State::ERROR;
                break;
            }

            put_back_char();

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
                put_back_char();
                end_proc();
            }

            break;

        case State::AT:
            save_char();

            if (tolower(current_char) == 'r')
                state = State::AT_R;

            else
                state = State::ERROR;

            break;

        case State::AT_R:
            save_char();

            if (current_char >= '0' && current_char <= '4')
                end_proc();

            else
                state = State::ERROR;

            break;

        case State::STRING:
            if (current_char == buffer.front())
                end_proc();

            else
                save_char();

            break;

        case State::ERROR:
            throw ParseError("unexpected characters", _current_line);
    }
}

void Lex::end_proc()
{
    if (!buffer.empty()) {
        has_new_symbol = true;

        if (isdigit(buffer.front()))
            _symbols.push_back(
                Terminal{ TerminalType::INTEGER, strtoul(buffer.c_str(), nullptr, 0), _current_line }
            );
        else if (buffer.front() == '\'' || buffer.front() == '"') {
            buffer.erase(buffer.cbegin());
            _symbols.push_back(Terminal{ TerminalType::STRING, buffer, _current_line });

        } else {
            std::string b;
            std::transform(buffer.cbegin(), buffer.cend(), std::back_inserter(b), tolower);

            if (all_fixed_symbols.count(b)) {
                _symbols.push_back(
                    Terminal{ all_fixed_symbols.at(b), TerminalValType{  }, _current_line }
                );

                if (b == "\n") // let NEWLINE be the last token of a line
                    _current_line++;

                if (b == "end")
                    _stop_requested = true;

            } else
                _symbols.push_back(
                    Terminal{ TerminalType::IDENTIFIER, buffer, _current_line }
                );
        }
    }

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

#include <fstream>
#include <iostream>
int main(int argc, char *argv[])
{
    std::ifstream ifs(argv[1]);
    Lex lex(std::cin);
    unsigned last_line = 1;

    for (const Terminal &i : lex) {
        if (i.line != last_line) {
            last_line = i.line;
            std::cout << std::endl;
        }

        std::cout << "<" << static_cast<unsigned>(i.type) << ",";

        switch (i.type) {
            case TerminalType::INTEGER:
                std::cout << std::get<unsigned long>(i.val);
                break;

            case TerminalType::IDENTIFIER:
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
