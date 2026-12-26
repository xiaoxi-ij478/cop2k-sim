#include <algorithm>
#include <type_traits>
#include <unordered_map>
#include <iostream>

#include "parser.hpp"

namespace COP2000Sim::Opcode
{
void Parser::parse()
{
    state_stack.push(0);
    symbol_stack.push(Terminal{ TerminalType::SEOF });

    while (true) {
        const auto &action =
            ACTION.at(
                state_stack.top()
            ).at(
                static_cast<unsigned>(current_symbol().type)
            );

        switch (action.action) {
            case ActionType::SHIFT:
                symbol_stack.push(current_symbol());
                state_stack.push(std::get<unsigned>(action.action_data));
                take_next();
                break;

            case ActionType::REDUCTION: {
                    const auto &action_data = std::get<Generator>(action.action_data);
                    std::vector<GeneratorSymbolType> syms;

                    for (
                        auto it = action_data.components.crbegin();
                        it != action_data.components.crend();
                        it++
                    ) {
                        // *INDENT-OFF*
                        std::visit(
                            [this]<typename T>(const T &v) {
                                if constexpr (std::is_same_v<T, NonTerminalType>) {
                                    if (v != std::get<NonTerminal>(symbol_stack.top()).type)
                                        abort();
                                } else if constexpr (std::is_same_v<T, TerminalType>) {
                                    if (v != std::get<Terminal>(symbol_stack.top()).type)
                                        abort();
                                }
                            },
                            *it
                        );
                        // *INDENT-ON*
                        syms.push_back(std::move(symbol_stack.top()));
                        symbol_stack.pop();
                        state_stack.pop();
                    }

                    std::reverse(syms.begin(), syms.end());
                    symbol_stack.push((this->*action_data.action_func)(syms));

                    if (
                        std::get<NonTerminal>(symbol_stack.top()).type != action_data.target_sym
                    )
                        abort();

                    const auto &gaction =
                        GOTO.at(
                            state_stack.top()
                        ).at(
                            static_cast<unsigned>(std::get<NonTerminal>(symbol_stack.top()).type)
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
                goto done;

            case ActionType::ERROR:
                error("unexpected token");
        }
    }

done:
    ;
}
}

#include <iostream>
#include <iomanip>

int main()
{
    using namespace COP2000Sim::Opcode;
    Lex lex(std::cin);
    Opcode opcode;
    Parser parser(lex, opcode);
    parser.parse();
    std::cout << std::showbase;

    for (unsigned i = 0; i < OPCODE_SIZE; i++) {
        const auto &ins = opcode.instructions().at(i);
        std::cout << "instruction " << std::hex << (i << 2) << std::dec << " is "
                  << (ins ? "" : "not ") << "defined" << std::endl;

        if (ins) {
            std::cout << "micro programs:" << std::endl;

            for (unsigned j = 0; j < 4; j++)
                std::cout << j << " " << ins->microprogram.signals.at(j).to_string() <<
                          std::endl;
        }
    }
}
