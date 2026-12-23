#include <array>
#include <stack>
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
    IFPROG,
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

// *INDENT-OFF*
using NonTerminalValType = std::variant<
    unsigned // TODO placeholder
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

using GeneratorSymbolType = std::variant<NonTerminalType, TerminalType>;

struct Generator {
    NonTerminalType target_sym;
    std::vector<GeneratorSymbolType> components;
};

using ActionDataType = std::variant<unsigned, Generator>;

struct Action {
    ActionType action;
    ActionDataType action_data;
};

// 1D is state, 2D is symbol
std::array<std::array<Action, 39>, 82> ACTION{{
#include "action.cpp"
    }};

std::array<std::array<Action, 17>, 82> GOTO{{
#include "goto.cpp"
    }};

class Parser
{
        Lex &lex;
        Lex::iterator symbol_it;
        std::stack<unsigned> state_stack;
        std::stack<GeneratorSymbolType> symbol_stack;

        // utilities
        void error(const std::string &msg)
        {
            throw ParseError{ msg, lex.current_line() };
        }

        void take_next()
        {
            symbol_it++;
        }

        void put_back()
        {
            symbol_it--;
        }

        const Terminal &current_symbol()
        {
            return *symbol_it;
        }

    public:
        Parser(Lex &lex) :
            lex(lex),
            symbol_it(lex.begin()),
            state_stack(),
            symbol_stack()
        {
        }

        void parse()
        {
            state_stack.push(0);
            symbol_stack.push(TerminalType::SEOF);

            while (true) {
                const auto &action =
                    ACTION.at(
                        state_stack.top()
                    ).at(
                        static_cast<unsigned>(current_symbol().type)
                    );

                switch (action.action) {
                    case ActionType::SHIFT:
                        symbol_stack.push(current_symbol().type);
                        state_stack.push(std::get<unsigned>(action.action_data));
                        take_next();
                        break;

                    case ActionType::REDUCTION: {
                            const auto &comp = std::get<Generator>(action.action_data).components;

                            for (auto it = comp.crbegin(); it != comp.crend(); it++) {
                                if (symbol_stack.top() != *it)
                                    abort();

                                symbol_stack.pop();
                                state_stack.pop();
                            }

                            symbol_stack.push(std::get<Generator>(action.action_data).target_sym);
                            const auto &gaction =
                                GOTO.at(
                                    state_stack.top()
                                ).at(
                                    static_cast<unsigned>(std::get<NonTerminalType>(symbol_stack.top()))
                                );

                            switch (gaction.action) {
                                case ActionType::SHIFT:
                                    state_stack.push(std::get<unsigned>(gaction.action_data));
                                    break;

                                case ActionType::ERROR:
                                    error("unexpected token");
                                    break;

                                default:
                                    abort();
                            }

                            break;
                        }

                    case ActionType::ACCEPT:
                        return;

                    case ActionType::ERROR:
                        error("unexpected token");
                }
            }
        }

};

#include <iostream>

int main()
{
    Lex lex(std::cin);
    Parser parser(lex);
    parser.parse();
}
