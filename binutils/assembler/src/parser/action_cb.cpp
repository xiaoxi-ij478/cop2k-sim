#include <type_traits>

#include "assembler/parser/parser.hpp"

namespace COP2000Sim::Assembler::Parser
{
/// PROG -> PROG INST
NonTerminal Parser::_action_PROG_from_PROG_INST(
    const std::vector<GeneratorSymbolType> &
)
{
    return NonTerminal{ NonTerminalType::PROG, NonTerminalValType{  } };
}

/// PROG -> ε
NonTerminal Parser::_action_PROG_from_(
    const std::vector<GeneratorSymbolType> &
)
{
    return NonTerminal{ NonTerminalType::PROG, NonTerminalValType{  } };
}

/// INST -> LABEL INNERINST NEWLINE
NonTerminal Parser::_action_INST_from_LABEL_INNERINST_NEWLINE(
    const std::vector<GeneratorSymbolType> &arg
)
{
    std::optional<InstructionType> inst{
        std::get<std::optional<InstructionType>>(
            std::get<NonTerminal>(std::move(arg.at(1))).val
        )
    };

    if (inst) {
        // *INDENT-OFF*
        std::visit(
            [this]<typename T>(const T &v) {
                if constexpr(std::is_same_v<T, GeneralInstruction>) {
                    current_addr++;
                    if (
                        v.src.type == OperandType::MEMADDR ||
                        v.src.type == OperandType::IMMED
                    )
                        current_addr++;
                    if (
                        v.dst.type == OperandType::MEMADDR ||
                        v.dst.type == OperandType::IMMED
                    )
                        current_addr++;
                } else if constexpr(std::is_same_v<T, SpecialInstruction>)
                    switch (v.type) {
                        case SpecialInstructionType::DATA:
                            current_addr += std::get<std::string>(v.val).size();
                            break;
                        case SpecialInstructionType::CONST:
                            consts.emplace(
                                std::get<ConstDefinition>(v.val).name,
                                std::get<ConstDefinition>(v.val).val
                            );
                            break;
                        default:
                            break;
                    }
            },
            *inst
        );
        // *INDENT-ON*

        if (current_addr > 255)
            throw ParseError{ "storage will overflow", lex.current_line() };

        _instructions.push_back(std::move(*inst));
    }
    return NonTerminal{ NonTerminalType::INST, NonTerminalValType{  } };
}

/// LABEL -> LABEL IDENTIFIER COLON
NonTerminal Parser::_action_LABEL_from_LABEL_IDENTIFIER_COLON(
    const std::vector<GeneratorSymbolType> &arg
)
{
    std::string name{ std::get<std::string>(std::get<Terminal>(std::move(arg.at(1))).val) };
    labels.emplace(name, current_addr);

    if (unbound_label_list.count(name)) {
        for (unsigned i : unbound_label_list.at(name)) {
            auto &instruction = std::get<GeneralInstruction>(_instructions.at(i));

            if (instruction.src.type != OperandType::NONE)
                *instruction.src.val = current_addr;

            if (instruction.dst.type != OperandType::NONE)
                *instruction.dst.val = current_addr;
        }

        unbound_label_list.erase(name);
    }

    return NonTerminal{ NonTerminalType::LABEL, Label{ std::move(name), current_addr } };
}

/// LABEL -> ε
NonTerminal Parser::_action_LABEL_from_(
    const std::vector<GeneratorSymbolType> &
)
{
    return NonTerminal{ NonTerminalType::LABEL, NonTerminalValType{  } };
}

/// INNERINST -> SINST
NonTerminal Parser::_action_INNERINST_from_SINST(
    const std::vector<GeneratorSymbolType> &arg
)
{
    return NonTerminal{
        NonTerminalType::INNERINST,
        InstructionType{
            std::get<SpecialInstruction>(std::get<NonTerminal>(std::move(arg.at(0))).val)
        }
    };
}

/// INNERINST -> GINST
NonTerminal Parser::_action_INNERINST_from_GINST(
    const std::vector<GeneratorSymbolType> &arg
)
{
    return NonTerminal{
        NonTerminalType::INNERINST,
        InstructionType{
            std::get<GeneralInstruction>(std::get<NonTerminal>(std::move(arg.at(0))).val)
        }
    };
}

/// INNERINST -> ε
NonTerminal Parser::_action_INNERINST_from_(
    const std::vector<GeneratorSymbolType> &
)
{
    return NonTerminal{
        NonTerminalType::INNERINST,
        std::optional<InstructionType>{  }
    };
}

/// SINST -> IDENTIFIER EQU EXPR
NonTerminal Parser::_action_SINST_from_IDENTIFIER_EQU_EXPR(
    const std::vector<GeneratorSymbolType> &arg
)
{
    return NonTerminal{
        NonTerminalType::SINST,
        SpecialInstruction{
            SpecialInstructionType::CONST,
            ConstDefinition{
                std::get<std::string>(std::get<Terminal>(std::move(arg.at(0))).val),
                std::get<unsigned char>(std::get<NonTerminal>(std::move(arg.at(2))).val)
            }
        }
    };
}

/// SINST -> END
NonTerminal Parser::_action_SINST_from_END(
    const std::vector<GeneratorSymbolType> &
)
{
    return NonTerminal{
        NonTerminalType::SINST,
        SpecialInstruction{
            SpecialInstructionType::END,
            SpecialInstructionValType{  }
        }
    };
}

/// SINST -> DB DATA
NonTerminal Parser::_action_SINST_from_DB_DATA(
    const std::vector<GeneratorSymbolType> &arg
)
{
    return NonTerminal{
        NonTerminalType::SINST,
        SpecialInstruction{
            SpecialInstructionType::DATA,
            std::get<std::string>(std::get<NonTerminal>(std::move(arg.at(1))).val)
        }
    };
}

/// SINST -> ORG EXPR
NonTerminal Parser::_action_SINST_from_ORG_EXPR(
    const std::vector<GeneratorSymbolType> &arg
)
{
    return NonTerminal{
        NonTerminalType::SINST,
        SpecialInstruction{
            SpecialInstructionType::ORIGIN,
            std::get<unsigned char>(std::get<NonTerminal>(std::move(arg.at(1))).val)
        }
    };
}

/// GINST -> IDENTIFIER
NonTerminal Parser::_action_GINST_from_IDENTIFIER(
    const std::vector<GeneratorSymbolType> &arg
)
{
    return NonTerminal{
        NonTerminalType::GINST,
        GeneralInstruction{
            std::get<std::string>(std::get<Terminal>(std::move(arg.at(0))).val),
            Operand{ OperandType::NONE, OperandValType{  } },
            Operand{ OperandType::NONE, OperandValType{  } }
        }
    };
}

/// GINST -> IDENTIFIER OPER
NonTerminal Parser::_action_GINST_from_IDENTIFIER_OPER(
    const std::vector<GeneratorSymbolType> &arg
)
{
    return NonTerminal{
        NonTerminalType::GINST,
        GeneralInstruction{
            std::get<std::string>(std::get<Terminal>(std::move(arg.at(0))).val),
            std::get<Operand>(std::get<NonTerminal>(std::move(arg.at(1))).val),
            Operand{ OperandType::NONE, OperandValType{  } }
        }
    };
}

/// GINST -> IDENTIFIER OPER COMMA OPER
NonTerminal Parser::_action_GINST_from_IDENTIFIER_OPER_COMMA_OPER(
    const std::vector<GeneratorSymbolType> &arg
)
{
    return NonTerminal{
        NonTerminalType::GINST,
        GeneralInstruction{
            std::get<std::string>(std::get<Terminal>(std::move(arg.at(0))).val),
            std::get<Operand>(std::get<NonTerminal>(std::move(arg.at(1))).val),
            std::get<Operand>(std::get<NonTerminal>(std::move(arg.at(3))).val)
        }
    };
}

/// DATA -> DATA COMMA STRING
NonTerminal Parser::_action_DATA_from_DATA_COMMA_STRING(
    const std::vector<GeneratorSymbolType> &arg
)
{
    std::string s{ std::get<std::string>(std::get<NonTerminal>(std::move(arg.at(0))).val) };
    s.append(std::get<std::string>(std::get<Terminal>(std::move(arg.at(2))).val));
    return NonTerminal{ NonTerminalType::DATA, std::move(s) };
}

/// DATA -> DATA COMMA EXPR
NonTerminal Parser::_action_DATA_from_DATA_COMMA_EXPR(
    const std::vector<GeneratorSymbolType> &arg
)
{
    std::string s{ std::get<std::string>(std::get<NonTerminal>(std::move(arg.at(0))).val) };
    s.push_back(std::get<unsigned char>(std::get<NonTerminal>(std::move(arg.at(2))).val));
    return NonTerminal{ NonTerminalType::DATA, std::move(s) };
}

/// DATA -> STRING
NonTerminal Parser::_action_DATA_from_STRING(
    const std::vector<GeneratorSymbolType> &arg
)
{
    return NonTerminal{
        NonTerminalType::DATA,
        std::get<std::string>(std::get<Terminal>(std::move(arg.at(0))).val)
    };
}

/// DATA -> EXPR
NonTerminal Parser::_action_DATA_from_EXPR(
    const std::vector<GeneratorSymbolType> &arg
)
{
    return NonTerminal{
        NonTerminalType::DATA,
        std::string{
            std::get<unsigned char>(std::get<NonTerminal>(std::move(arg.at(0))).val)
        }
    };
}

/// OPER -> A
NonTerminal Parser::_action_OPER_from_A(
    const std::vector<GeneratorSymbolType> &
)
{
    return NonTerminal{
        NonTerminalType::OPER,
        Operand{ OperandType::A, OperandValType{  } }
    };
}

/// OPER -> R0
NonTerminal Parser::_action_OPER_from_R0(
    const std::vector<GeneratorSymbolType> &
)
{
    return NonTerminal{
        NonTerminalType::OPER,
        Operand{
            OperandType::REGISTER,
            OperandValType{ std::in_place, static_cast<unsigned char>(0) }
        }
    };
}

/// OPER -> R1
NonTerminal Parser::_action_OPER_from_R1(
    const std::vector<GeneratorSymbolType> &
)
{
    return NonTerminal{
        NonTerminalType::OPER,
        Operand{
            OperandType::REGISTER,
            OperandValType{ std::in_place, static_cast<unsigned char>(1) }
        }
    };
}

/// OPER -> R2
NonTerminal Parser::_action_OPER_from_R2(
    const std::vector<GeneratorSymbolType> &
)
{
    return NonTerminal{
        NonTerminalType::OPER,
        Operand{
            OperandType::REGISTER,
            OperandValType{ std::in_place, static_cast<unsigned char>(2) }
        }
    };
}

/// OPER -> R3
NonTerminal Parser::_action_OPER_from_R3(
    const std::vector<GeneratorSymbolType> &
)
{
    return NonTerminal{
        NonTerminalType::OPER,
        Operand{
            OperandType::REGISTER,
            OperandValType{ std::in_place, static_cast<unsigned char>(3) }
        }
    };
}

/// OPER -> AT_R0
NonTerminal Parser::_action_OPER_from_AT_R0(
    const std::vector<GeneratorSymbolType> &
)
{
    return NonTerminal{
        NonTerminalType::OPER,
        Operand{
            OperandType::REGISTER_MEMADDR,
            OperandValType{ std::in_place, static_cast<unsigned char>(0) }
        }
    };
}

/// OPER -> AT_R1
NonTerminal Parser::_action_OPER_from_AT_R1(
    const std::vector<GeneratorSymbolType> &
)
{
    return NonTerminal{
        NonTerminalType::OPER,
        Operand{
            OperandType::REGISTER_MEMADDR,
            OperandValType{ std::in_place, static_cast<unsigned char>(1) }
        }
    };
}

/// OPER -> AT_R2
NonTerminal Parser::_action_OPER_from_AT_R2(
    const std::vector<GeneratorSymbolType> &
)
{
    return NonTerminal{
        NonTerminalType::OPER,
        Operand{
            OperandType::REGISTER_MEMADDR,
            OperandValType{ std::in_place, static_cast<unsigned char>(2) }
        }
    };
}

/// OPER -> AT_R3
NonTerminal Parser::_action_OPER_from_AT_R3(
    const std::vector<GeneratorSymbolType> &
)
{
    return NonTerminal{
        NonTerminalType::OPER,
        Operand{
            OperandType::REGISTER_MEMADDR,
            OperandValType{ std::in_place, static_cast<unsigned char>(3) }
        }
    };
}

/// OPER -> HASH EXPR
NonTerminal Parser::_action_OPER_from_HASH_EXPR(
    const std::vector<GeneratorSymbolType> &arg
)
{
    return NonTerminal{
        NonTerminalType::OPER,
        Operand{
            OperandType::IMMED,
            std::get<unsigned char>(std::get<NonTerminal>(std::move(arg.at(1))).val)
        }
    };
}

/// OPER -> EXPR
NonTerminal Parser::_action_OPER_from_EXPR(
    const std::vector<GeneratorSymbolType> &arg
)
{
    return NonTerminal{
        NonTerminalType::OPER,
        Operand{
            OperandType::MEMADDR,
            std::get<unsigned char>(std::get<NonTerminal>(std::move(arg.at(0))).val)
        }
    };
}

/// OPER -> HASH IDENTIFIER
NonTerminal Parser::_action_OPER_from_HASH_IDENTIFIER(
    const std::vector<GeneratorSymbolType> &arg
)
{
    std::string name{
        std::get<std::string>(std::get<Terminal>(std::move(arg.at(1))).val)
    };

    if (consts.count(name))
        return NonTerminal{
        NonTerminalType::OPER,
        Operand{ OperandType::IMMED, consts.at(name) }
    };

    if (labels.count(name))
        return NonTerminal{
        NonTerminalType::OPER,
        Operand{ OperandType::IMMED, labels.at(name) }
    };

    if (!unbound_label_list.count(name))
        unbound_label_list.emplace(name, decltype(unbound_label_list.cbegin()->second) {  });
    unbound_label_list.at(name).push_back(_instructions.size());
    return NonTerminal{
        NonTerminalType::OPER,
        Operand{ OperandType::IMMED, 0 }
    };
}

/// OPER -> IDENTIFIER
NonTerminal Parser::_action_OPER_from_IDENTIFIER(
    const std::vector<GeneratorSymbolType> &arg
)
{
    std::string name{
        std::get<std::string>(std::get<Terminal>(std::move(arg.at(0))).val)
    };

    if (consts.count(name))
        return NonTerminal{
        NonTerminalType::OPER,
        Operand{ OperandType::MEMADDR, consts.at(name) }
    };

    if (labels.count(name))
        return NonTerminal{
        NonTerminalType::OPER,
        Operand{ OperandType::MEMADDR, labels.at(name) }
    };

    if (!unbound_label_list.count(name))
        unbound_label_list.emplace(name, decltype(unbound_label_list.cbegin()->second) {  });
    unbound_label_list.at(name).push_back(_instructions.size());
    return NonTerminal{
        NonTerminalType::OPER,
        Operand{ OperandType::MEMADDR, 0 }
    };
}

/// EXPR -> EXPR VERTICAL_BAR OREXPR
NonTerminal Parser::_action_EXPR_from_EXPR_VERTICAL_BAR_OREXPR(
    const std::vector<GeneratorSymbolType> &arg
)
{
    return NonTerminal{
        NonTerminalType::EXPR,
        static_cast<unsigned char>(
            std::get<unsigned char>(
                std::get<NonTerminal>(std::move(arg.at(0))).val
            ) | std::get<unsigned char>(
                std::get<NonTerminal>(std::move(arg.at(2))).val
            )
        )
    };
}

/// EXPR -> OREXPR
NonTerminal Parser::_action_EXPR_from_OREXPR(
    const std::vector<GeneratorSymbolType> &arg
)
{
    return NonTerminal{
        NonTerminalType::EXPR,
        std::get<unsigned char>(std::get<NonTerminal>(std::move(arg.at(0))).val)
    };
}

/// OREXPR -> OREXPR CIRCUMFLEX XOREXPR
NonTerminal Parser::_action_OREXPR_from_OREXPR_CIRCUMFLEX_XOREXPR(
    const std::vector<GeneratorSymbolType> &arg
)
{
    return NonTerminal{
        NonTerminalType::OREXPR,
        static_cast<unsigned char>(
            std::get<unsigned char>(
                std::get<NonTerminal>(std::move(arg.at(0))).val
            ) ^ std::get<unsigned char>(
                std::get<NonTerminal>(std::move(arg.at(2))).val
            )
        )
    };
}

/// OREXPR -> XOREXPR
NonTerminal Parser::_action_OREXPR_from_XOREXPR(
    const std::vector<GeneratorSymbolType> &arg
)
{
    return NonTerminal{
        NonTerminalType::OREXPR,
        std::get<unsigned char>(std::get<NonTerminal>(std::move(arg.at(0))).val)
    };
}

/// XOREXPR -> XOREXPR AMPERSAND ANDEXPR
NonTerminal Parser::_action_XOREXPR_from_XOREXPR_AMPERSAND_ANDEXPR(
    const std::vector<GeneratorSymbolType> &arg
)
{
    return NonTerminal{
        NonTerminalType::XOREXPR,
        static_cast<unsigned char>(
            std::get<unsigned char>(
                std::get<NonTerminal>(std::move(arg.at(0))).val
            ) & std::get<unsigned char>(
                std::get<NonTerminal>(std::move(arg.at(2))).val
            )
        )
    };
}

/// XOREXPR -> ANDEXPR
NonTerminal Parser::_action_XOREXPR_from_ANDEXPR(
    const std::vector<GeneratorSymbolType> &arg
)
{
    return NonTerminal{
        NonTerminalType::XOREXPR,
        std::get<unsigned char>(std::get<NonTerminal>(std::move(arg.at(0))).val)
    };
}

/// ANDEXPR -> ANDEXPR LESS_THAN SHIFTEXPR
NonTerminal Parser::_action_ANDEXPR_from_ANDEXPR_LESS_THAN_SHIFTEXPR(
    const std::vector<GeneratorSymbolType> &arg
)
{
    return NonTerminal{
        NonTerminalType::ANDEXPR,
        static_cast<unsigned char>(
            std::get<unsigned char>(
                std::get<NonTerminal>(std::move(arg.at(0))).val
            ) << std::get<unsigned char>(
                std::get<NonTerminal>(std::move(arg.at(2))).val
            )
        )
    };
}

/// ANDEXPR -> ANDEXPR GREATER_THAN SHIFTEXPR
NonTerminal Parser::_action_ANDEXPR_from_ANDEXPR_GREATER_THAN_SHIFTEXPR(
    const std::vector<GeneratorSymbolType> &arg
)
{
    return NonTerminal{
        NonTerminalType::ANDEXPR,
        static_cast<unsigned char>(
            std::get<unsigned char>(
                std::get<NonTerminal>(std::move(arg.at(0))).val
            ) >> std::get<unsigned char>(
                std::get<NonTerminal>(std::move(arg.at(2))).val
            )
        )
    };
}

/// ANDEXPR -> SHIFTEXPR
NonTerminal Parser::_action_ANDEXPR_from_SHIFTEXPR(
    const std::vector<GeneratorSymbolType> &arg
)
{
    return NonTerminal{
        NonTerminalType::ANDEXPR,
        std::get<unsigned char>(std::get<NonTerminal>(std::move(arg.at(0))).val)
    };
}

/// SHIFTEXPR -> SHIFTEXPR PLUS ADDEXPR
NonTerminal Parser::_action_SHIFTEXPR_from_SHIFTEXPR_PLUS_ADDEXPR(
    const std::vector<GeneratorSymbolType> &arg
)
{
    return NonTerminal{
        NonTerminalType::SHIFTEXPR,
        static_cast<unsigned char>(
            std::get<unsigned char>(
                std::get<NonTerminal>(std::move(arg.at(0))).val
            ) + std::get<unsigned char>(
                std::get<NonTerminal>(std::move(arg.at(2))).val
            )
        )
    };
}

/// SHIFTEXPR -> SHIFTEXPR DASH ADDEXPR
NonTerminal Parser::_action_SHIFTEXPR_from_SHIFTEXPR_DASH_ADDEXPR(
    const std::vector<GeneratorSymbolType> &arg
)
{
    return NonTerminal{
        NonTerminalType::SHIFTEXPR,
        static_cast<unsigned char>(
            std::get<unsigned char>(
                std::get<NonTerminal>(std::move(arg.at(0))).val
            ) - std::get<unsigned char>(
                std::get<NonTerminal>(std::move(arg.at(2))).val
            )
        )
    };
}

/// SHIFTEXPR -> ADDEXPR
NonTerminal Parser::_action_SHIFTEXPR_from_ADDEXPR(
    const std::vector<GeneratorSymbolType> &arg
)
{
    return NonTerminal{
        NonTerminalType::SHIFTEXPR,
        std::get<unsigned char>(std::get<NonTerminal>(std::move(arg.at(0))).val)
    };
}

/// ADDEXPR -> ADDEXPR ASTERISK MULEXPR
NonTerminal Parser::_action_ADDEXPR_from_ADDEXPR_ASTERISK_MULEXPR(
    const std::vector<GeneratorSymbolType> &arg
)
{
    return NonTerminal{
        NonTerminalType::ADDEXPR,
        static_cast<unsigned char>(
            std::get<unsigned char>(
                std::get<NonTerminal>(std::move(arg.at(0))).val
            ) *std::get<unsigned char>(
                std::get<NonTerminal>(std::move(arg.at(2))).val
            )
        )
    };
}

/// ADDEXPR -> ADDEXPR SOLIDUS MULEXPR
NonTerminal Parser::_action_ADDEXPR_from_ADDEXPR_SOLIDUS_MULEXPR(
    const std::vector<GeneratorSymbolType> &arg
)
{
    return NonTerminal{
        NonTerminalType::ADDEXPR,
        static_cast<unsigned char>(
            std::get<unsigned char>(
                std::get<NonTerminal>(std::move(arg.at(0))).val
            ) / std::get<unsigned char>(
                std::get<NonTerminal>(std::move(arg.at(2))).val
            )
        )
    };
}

/// ADDEXPR -> ADDEXPR PERCENT MULEXPR
NonTerminal Parser::_action_ADDEXPR_from_ADDEXPR_PERCENT_MULEXPR(
    const std::vector<GeneratorSymbolType> &arg
)
{
    return NonTerminal{
        NonTerminalType::ADDEXPR,
        static_cast<unsigned char>(
            std::get<unsigned char>(
                std::get<NonTerminal>(std::move(arg.at(0))).val
            ) % std::get<unsigned char>(
                std::get<NonTerminal>(std::move(arg.at(2))).val
            )
        )
    };
}

/// ADDEXPR -> MULEXPR
NonTerminal Parser::_action_ADDEXPR_from_MULEXPR(
    const std::vector<GeneratorSymbolType> &arg
)
{
    return NonTerminal{
        NonTerminalType::ADDEXPR,
        std::get<unsigned char>(std::get<NonTerminal>(std::move(arg.at(0))).val)
    };
}

/// MULEXPR -> EXCLAMATION MULEXPR
NonTerminal Parser::_action_MULEXPR_from_EXCLAMATION_MULEXPR(
    const std::vector<GeneratorSymbolType> &arg
)
{
    return NonTerminal{
        NonTerminalType::MULEXPR,
        static_cast<unsigned char>(
            ~std::get<unsigned char>(std::get<NonTerminal>(std::move(arg.at(1))).val)
        )
    };
}

/// MULEXPR -> DASH MULEXPR
NonTerminal Parser::_action_MULEXPR_from_DASH_MULEXPR(
    const std::vector<GeneratorSymbolType> &arg
)
{
    return NonTerminal{
        NonTerminalType::MULEXPR,
        static_cast<unsigned char>(
            -std::get<unsigned char>(std::get<NonTerminal>(std::move(arg.at(1))).val)
        )
    };
}

/// MULEXPR -> PLUS MULEXPR
NonTerminal Parser::_action_MULEXPR_from_PLUS_MULEXPR(
    const std::vector<GeneratorSymbolType> &arg
)
{
    return NonTerminal{
        NonTerminalType::MULEXPR,
        static_cast<unsigned char>(
            +std::get<unsigned char>(std::get<NonTerminal>(std::move(arg.at(1))).val)
        )
    };
}

/// MULEXPR -> NOTEXPR
NonTerminal Parser::_action_MULEXPR_from_NOTEXPR(
    const std::vector<GeneratorSymbolType> &arg
)
{
    return NonTerminal{
        NonTerminalType::MULEXPR,
        std::get<unsigned char>(std::get<NonTerminal>(std::move(arg.at(0))).val)
    };
}

/// NOTEXPR -> LEFT_PAREN EXPR RIGHT_PAREN
NonTerminal Parser::_action_NOTEXPR_from_LEFT_PAREN_EXPR_RIGHT_PAREN(
    const std::vector<GeneratorSymbolType> &arg
)
{
    return NonTerminal{
        NonTerminalType::NOTEXPR,
        std::get<unsigned char>(std::get<NonTerminal>(std::move(arg.at(1))).val)
    };
}

/// NOTEXPR -> DOLLAR
NonTerminal Parser::_action_NOTEXPR_from_DOLLAR(
    const std::vector<GeneratorSymbolType> &
)
{
    return NonTerminal{
        NonTerminalType::NOTEXPR,
        static_cast<unsigned char>(current_addr)
    };
}

/// NOTEXPR -> INTEGER
NonTerminal Parser::_action_NOTEXPR_from_INTEGER(
    const std::vector<GeneratorSymbolType> &arg
)
{
    return NonTerminal{
        NonTerminalType::NOTEXPR,
        static_cast<unsigned char>(
            std::get<unsigned long>(std::get<Terminal>(std::move(arg.at(0))).val)
        )
    };
}

/// NOTEXPR -> STRING
NonTerminal Parser::_action_NOTEXPR_from_STRING(
    const std::vector<GeneratorSymbolType> &arg
)
{
    return NonTerminal{
        NonTerminalType::NOTEXPR,
        static_cast<unsigned char>(
            std::get<std::string>(std::get<Terminal>(std::move(arg.at(0))).val).at(0)
        )
    };
}

/// NOTEXPR -> IDENTIFIER
NonTerminal Parser::_action_NOTEXPR_from_IDENTIFIER(
    const std::vector<GeneratorSymbolType> &arg
)
{
    std::string var_name{ std::get<std::string>(std::get<Terminal>(std::move(arg.at(0))).val) };

    if (!consts.count(var_name))
        error(std::string{ "undefined constant " } + var_name);
    return NonTerminal{ NonTerminalType::NOTEXPR, consts.at(std::move(var_name)) };
}
}
