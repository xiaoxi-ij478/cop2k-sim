#include <algorithm>
#include <cctype>
#include <unordered_map>

#include "opcode/parser/lex.hpp"

namespace COP2000Sim::Opcode::Parser
{
static const std::unordered_map<std::string, TerminalType> all_fixed_symbols{
    { "a",   TerminalType::A             },
    { "mm",  TerminalType::MEMADDR       },
    { "#ii", TerminalType::IMMED         },
    { "r?",  TerminalType::REGISTER      },
    { "@r?", TerminalType::REG_MEMADDR   },
    { "@",   TerminalType::AT            },
    { "{",   TerminalType::LEFT_BRACKET  },
    { "}",   TerminalType::RIGHT_BRACKET },
    { ";",   TerminalType::SEMICOLON     },
    { ",",   TerminalType::COMMA         },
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
                if (current_char == '\n')
                    _current_line++;

                break;
            }

            if (tolower(current_char) == 'r') {
                state = State::R;
                save_char();
                break;
            }

            if (is_idbeginchar(current_char)) {
                state = State::ID;
                save_char();
                break;
            }

            if (isdigit(current_char)) {
                save_char();
                state = current_char == '0' ? State::NUMBER_UNKBASE : State::NUMBER_DEC;
                break;
            }

            switch (current_char) {
                case '{':
                case '}':
                case ';':
                case ',':
                    save_char();
                    end_proc();
                    break;

                case '/':
                    state = State::SLASH;
                    break;

                case '@':
                    save_char();
                    state = State::AT;
                    break;

                case '#':
                    save_char();
                    state = State::HASH;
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

        case State::R:
            if (current_char == '?') {
                save_char();
                end_proc();

            } else if (is_idcontchar(current_char)) {
                save_char();
                state = State::ID;

            } else {
                put_back_char();
                end_proc();
            }

            break;

        case State::NUMBER_UNKBASE:
            if (tolower(current_char) == 'x') {
                save_char();
                state = State::NUMBER_HEX_BEGIN;

            } else if (current_char >= '0' && current_char <= '7') {
                save_char();
                state = State::NUMBER_OCT;

            } else if (is_idcontchar(current_char))
                state = State::ERROR;

            else {
                put_back_char();
                end_proc();
            }

            break;

        case State::NUMBER_DEC:
            if (isdigit(current_char))
                save_char();

            else if (is_idcontchar(current_char))
                state = State::ERROR;

            else {
                put_back_char();
                end_proc();
            }

            break;

        case State::NUMBER_HEX_BEGIN:
            if (isxdigit(current_char)) {
                save_char();
                state = State::NUMBER_HEX;

            } else
                state = State::ERROR;

            break;

        case State::NUMBER_HEX:
            if (isxdigit(current_char))
                save_char();

            else if (is_idcontchar(current_char))
                state = State::ERROR;

            else {
                put_back_char();
                end_proc();
            }

            break;

        case State::NUMBER_OCT:
            if (current_char >= '0' && current_char <= '7')
                save_char();

            else if (is_idcontchar(current_char))
                state = State::ERROR;

            else {
                put_back_char();
                end_proc();
            }

            break;

        case State::SLASH:
            switch (current_char) {
                case '/':
                    state = State::LINE_COMMENT;
                    break;

                case '*':
                    state = State::MULTI_COMMENT;
                    break;

                default:
                    state = State::ERROR;
                    break;
            }

            break;

        case State::HASH:
            save_char();
            state = tolower(current_char) == 'i' ? State::HASH_I : State::ERROR;
            break;

        case State::HASH_I:
            save_char();

            if (tolower(current_char) == 'i')
                end_proc();

            else
                state = State::ERROR;

            break;

        case State::LINE_COMMENT:
            if (current_char == '\n') {
                put_back_char();
                end_proc();
            }

            break;

        case State::MULTI_COMMENT:
            if (current_char == '\n')
                _current_line++;

            else if (current_char == '*')
                state = State::MULTI_COMMENT_BEFORE_END;

            break;

        case State::MULTI_COMMENT_BEFORE_END:
            if (current_char == '/')
                end_proc();

            else
                state = State::MULTI_COMMENT;

            break;

        case State::AT:
            if (tolower(current_char) == 'r') {
                state = State::AT_R;
                save_char();

            } else {
                put_back_char();
                end_proc();
            }

            break;

        case State::AT_R:
            if (current_char == '?') {
                save_char();
                end_proc();

            } else {
                // special case:
                // if it were '@rccc', treat it as '@' 'rccc' (at id)
                char r = buffer.back();
                buffer.pop_back();
                put_back_char();
                end_proc();
                buffer.push_back(r);
                state = State::ID;
            }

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
        else {
            std::string b;
            std::transform(buffer.cbegin(), buffer.cend(), std::back_inserter(b), tolower);

            if (all_fixed_symbols.count(b))
                _symbols.push_back(
                    Terminal{ all_fixed_symbols.at(b), TerminalValType{  }, _current_line }
                );
            else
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
}
