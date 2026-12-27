#ifndef OPCODE_PARSER_LEX_HPP_INCLUDED
#define OPCODE_PARSER_LEX_HPP_INCLUDED

#include <istream>
#include <iterator>
#include <list>
#include <set>

#include "opcode/parser/parser_common.hpp"

namespace COP2000Sim
{
namespace Opcode
{
namespace Parser
{
class Lex
{
        enum class State {
            BEGIN,
            ID,
            R,
            NUMBER_UNKBASE,
            NUMBER_DEC,
            NUMBER_HEX_BEGIN,
            NUMBER_HEX,
            NUMBER_OCT,
            SLASH,
            HASH,
            HASH_I,
            LINE_COMMENT,
            MULTI_COMMENT,
            MULTI_COMMENT_BEFORE_END,
            AT,
            AT_R,
            ERROR
        };

        struct _IteratorEndHelper {};

        // an iterator that automatically let lex to read the next symbol
        // when storage is exhausted
        struct _IteratorHelper {
            Lex &lex;
            std::list<Terminal>::const_iterator it;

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

            const Terminal &operator*()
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
        std::list<Terminal> _symbols;
        std::set<unsigned> _error_lines;
        std::istream &in_file;
        unsigned _current_line;
        char current_char;
        bool has_new_symbol;
        bool _stop_requested;

        void state_switch();
        void end_proc();

        void save_char()
        {
            buffer.push_back(current_char);
        }

        void put_back_char()
        {
            in_file.unget();
        }

    public:
        using iterator = _IteratorHelper;

        explicit Lex(std::istream &is) :
            state(State::BEGIN),
            buffer(),
            _symbols(),
            _error_lines(),
            in_file(is),
            _current_line(1),
            current_char(),
            has_new_symbol(false),
            _stop_requested(false)
        {
        }

        const decltype(_symbols) &symbols() const
        {
            return _symbols;
        }

        unsigned current_line() const
        {
            return _current_line;
        }

        const decltype(_error_lines) &error_lines() const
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
}
}
}

#endif // OPCODE_PARSER_LEX_HPP_INCLUDED
