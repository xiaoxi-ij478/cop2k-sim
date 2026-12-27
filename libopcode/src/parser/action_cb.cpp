#include <algorithm>
#include <cctype>

#include "opcode/parser/parser.hpp"

namespace COP2000Sim::Opcode::Parser
{
/// INSTS -> INSTS INST
NonTerminal Parser::_action_INSTS_from_INSTS_INST(
    const std::vector<GeneratorSymbolType> &arg
)
{
    opcode.insert(std::get<Instruction>(std::get<NonTerminal>(std::move(arg.at(
                                            1))).val));
    return NonTerminal{ NonTerminalType::INSTS, NonTerminalValType{  } };
}

/// INSTS -> ε
NonTerminal Parser::_action_INSTS_from_(
    const std::vector<GeneratorSymbolType> &
)
{
    return NonTerminal{ NonTerminalType::INSTS, NonTerminalValType{  } };
}

/// INST -> INSTDESC LEFT_BRACKET MICROPROGS RIGHT_BRACKET SEMICOLON
NonTerminal
Parser::_action_INST_from_INSTDESC_LEFT_BRACKET_MICROPROGS_RIGHT_BRACKET_SEMICOLON(
    const std::vector<GeneratorSymbolType> &arg
)
{
    InstructionDescription instdesc{
        std::get<InstructionDescription>(std::get<NonTerminal>(std::move(arg.at(0))).val)
    };
    return NonTerminal{
        NonTerminalType::INST,
        Instruction{
            std::move(instdesc.byte),
            std::move(instdesc.mnemonic),
            std::move(instdesc.desc),
            std::move(instdesc.srctype),
            std::move(instdesc.dsttype),
            std::move(instdesc.attributes),
            std::get<MicroProgram>(std::get<NonTerminal>(std::move(arg.at(2))).val)
        }
    };
}

/// INSTDESC -> IDENTIFIER AT INTEGER PROPERTIES
NonTerminal Parser::_action_INSTDESC_from_IDENTIFIER_AT_INTEGER_PROPERTIES(
    const std::vector<GeneratorSymbolType> &arg
)
{
    return NonTerminal{
        NonTerminalType::INSTDESC,
        InstructionDescription{
            std::get<unsigned long>(std::get<Terminal>(std::move(arg.at(2))).val),
            std::get<std::string>(std::get<Terminal>(std::move(arg.at(0))).val),
            std::string{  },
            OperandType::NONE,
            OperandType::NONE,
            std::get<std::vector<std::string>>(std::get<NonTerminal>(std::move(arg.at(3))).val),
        }
    };
}

/// INSTDESC -> IDENTIFIER OPER AT INTEGER PROPERTIES
NonTerminal Parser::_action_INSTDESC_from_IDENTIFIER_OPER_AT_INTEGER_PROPERTIES(
    const std::vector<GeneratorSymbolType> &arg
)
{
    return NonTerminal{
        NonTerminalType::INSTDESC,
        InstructionDescription{
            std::get<unsigned long>(std::get<Terminal>(std::move(arg.at(3))).val),
            std::get<std::string>(std::get<Terminal>(std::move(arg.at(0))).val),
            std::string{  },
            std::get<OperandType>(std::get<NonTerminal>(std::move(arg.at(1))).val),
            OperandType::NONE,
            std::get<std::vector<std::string>>(std::get<NonTerminal>(std::move(arg.at(4))).val),
        }
    };
}

/// INSTDESC -> IDENTIFIER OPER COMMA OPER AT INTEGER PROPERTIES
NonTerminal
Parser::_action_INSTDESC_from_IDENTIFIER_OPER_COMMA_OPER_AT_INTEGER_PROPERTIES(
    const std::vector<GeneratorSymbolType> &arg
)
{
    return NonTerminal{
        NonTerminalType::INSTDESC,
        InstructionDescription{
            std::get<unsigned long>(std::get<Terminal>(std::move(arg.at(5))).val),
            std::get<std::string>(std::get<Terminal>(std::move(arg.at(0))).val),
            std::string{  },
            std::get<OperandType>(std::get<NonTerminal>(std::move(arg.at(1))).val),
            std::get<OperandType>(std::get<NonTerminal>(std::move(arg.at(3))).val),
            std::get<std::vector<std::string>>(std::get<NonTerminal>(std::move(arg.at(6))).val),
        }
    };
}

/// OPER -> A
NonTerminal Parser::_action_OPER_from_A(
    const std::vector<GeneratorSymbolType> &
)
{
    return NonTerminal{ NonTerminalType::OPER, OperandType::A };
}

/// OPER -> REGISTER
NonTerminal Parser::_action_OPER_from_REGISTER(
    const std::vector<GeneratorSymbolType> &
)
{
    return NonTerminal{ NonTerminalType::OPER, OperandType::REGISTER };
}

/// OPER -> REG_MEMADDR
NonTerminal Parser::_action_OPER_from_REG_MEMADDR(
    const std::vector<GeneratorSymbolType> &
)
{
    return NonTerminal{ NonTerminalType::OPER, OperandType::REGISTER_MEMADDR };
}

/// OPER -> MEMADDR
NonTerminal Parser::_action_OPER_from_MEMADDR(
    const std::vector<GeneratorSymbolType> &
)
{
    return NonTerminal{ NonTerminalType::OPER, OperandType::MEMADDR };
}

/// OPER -> IMMED
NonTerminal Parser::_action_OPER_from_IMMED(
    const std::vector<GeneratorSymbolType> &
)
{
    return NonTerminal{ NonTerminalType::OPER, OperandType::IMMED };
}

/// PROPERTIES -> PROPERTIES PROPERTY
NonTerminal Parser::_action_PROPERTIES_from_PROPERTIES_PROPERTY(
    const std::vector<GeneratorSymbolType> &arg
)
{
    std::vector<std::string> props{
        std::get<std::vector<std::string>>(std::get<NonTerminal>(std::move(arg.at(0))).val)
    };
    props.push_back(
        std::get<std::string>(std::get<NonTerminal>(std::move(arg.at(1))).val)
    );
    return NonTerminal{ NonTerminalType::PROPERTIES, std::move(props) };
}

/// PROPERTIES -> ε
NonTerminal Parser::_action_PROPERTIES_from_(
    const std::vector<GeneratorSymbolType> &
)
{
    return NonTerminal{ NonTerminalType::PROPERTIES, std::vector<std::string>{  } };
}

/// PROPERTY -> IDENTIFIER
NonTerminal Parser::_action_PROPERTY_from_IDENTIFIER(
    const std::vector<GeneratorSymbolType> &arg
)
{
    return NonTerminal{
        NonTerminalType::PROPERTY,
        std::get<std::string>(std::get<Terminal>(std::move(arg.at(0))).val)
    };
}

/// MICROPROGS -> MICROPROGS MICROPROG
NonTerminal Parser::_action_MICROPROGS_from_MICROPROGS_MICROPROG(
    const std::vector<GeneratorSymbolType> &arg
)
{
    MicroProgram mp{
        std::get<MicroProgram>(std::get<NonTerminal>(std::move(arg.at(0))).val)
    };
    MicroProgramItem mpitem{
        std::get<MicroProgramItem>(std::get<NonTerminal>(std::move(arg.at(1))).val)
    };

    if (mpitem.offset > 3)
        throw MalformedInstructionError{ "micro program offset > 3" };

    mp.signals.at(mpitem.offset) = std::move(mpitem.microprogram);

    return NonTerminal{ NonTerminalType::MICROPROGS, std::move(mp) };
}

/// MICROPROGS -> ε
NonTerminal Parser::_action_MICROPROGS_from_(
    const std::vector<GeneratorSymbolType> &
)
{
    return NonTerminal{ NonTerminalType::MICROPROGS, MicroProgram{  } };
}

/// MICROPROG -> INTEGER LEFT_BRACKET SIGNALS RIGHT_BRACKET SEMICOLON
NonTerminal
Parser::_action_MICROPROG_from_INTEGER_LEFT_BRACKET_SIGNALS_RIGHT_BRACKET_SEMICOLON(
    const std::vector<GeneratorSymbolType> &arg
)
{
    return NonTerminal{
        NonTerminalType::MICROPROG,
        MicroProgramItem{
            std::get<unsigned long>(std::get<Terminal>(std::move(arg.at(0))).val),
            std::get<Signal>(std::get<NonTerminal>(std::move(arg.at(2))).val),
        }
    };
}

/// SIGNALS -> SIGNALS SIGNAL
NonTerminal Parser::_action_SIGNALS_from_SIGNALS_SIGNAL(
    const std::vector<GeneratorSymbolType> &arg
)
{
    Signal signal{ std::get<Signal>(std::get<NonTerminal>(std::move(arg.at(0))).val) };
    std::string name{ std::get<std::string>(std::get<NonTerminal>(std::move(arg.at(1))).val) };
    std::transform(name.begin(), name.end(), name.begin(), tolower);
#define SET_SIGNAL(n) if (name == #n) signal.n(false)
    SET_SIGNAL(xrd);
    else
        SET_SIGNAL(emwr);

    else
        SET_SIGNAL(emrd);

    else
        SET_SIGNAL(pcoe);

    else
        SET_SIGNAL(emen);

    else
        SET_SIGNAL(iren);

    else
        SET_SIGNAL(eint);

    else
        SET_SIGNAL(elp);

    else
        SET_SIGNAL(maren);

    else
        SET_SIGNAL(maroe);

    else
        SET_SIGNAL(outen);

    else
        SET_SIGNAL(sten);

    else
        SET_SIGNAL(rrd);

    else
        SET_SIGNAL(rwr);

    else
        SET_SIGNAL(cn);

    else
        SET_SIGNAL(fen);

    else
        SET_SIGNAL(x2);

    else
        SET_SIGNAL(x1);

    else
        SET_SIGNAL(x0);

    else
        SET_SIGNAL(wen);

    else
        SET_SIGNAL(aen);

    else
        SET_SIGNAL(s2);

    else
        SET_SIGNAL(s1);

    else
        SET_SIGNAL(s0);

    else
        throw MalformedInstructionError{ "invalid signal name" };

#undef SET_SIGNAL
    return NonTerminal { NonTerminalType::SIGNALS, std::move(signal) };
}

/// SIGNALS -> ε
NonTerminal Parser::_action_SIGNALS_from_(
    const std::vector<GeneratorSymbolType> &
)
{
    return NonTerminal{ NonTerminalType::SIGNALS, Signal{  } };
}

/// SIGNAL -> IDENTIFIER SEMICOLON
NonTerminal Parser::_action_SIGNAL_from_IDENTIFIER_SEMICOLON(
    const std::vector<GeneratorSymbolType> &arg
)
{
    return NonTerminal{
        NonTerminalType::SIGNAL,
        std::get<std::string>(std::get<Terminal>(std::move(arg.at(0))).val)
    };
}
}
