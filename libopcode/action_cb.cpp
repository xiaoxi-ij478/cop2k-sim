#include <algorithm>
#include <cctype>

#include "parser.hpp"

namespace COP2000Sim::Opcode
{
/// INSTS -> INSTS INST
NonTerminal Parser::_action_INSTS_from_INSTS_INST(
    const std::vector<GeneratorSymbolType> &
)
{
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
    const std::vector<GeneratorSymbolType> &
)
{
    return NonTerminal{ NonTerminalType::INST, NonTerminalValType{  } };
}

/// INSTDESC -> IDENTIFIER AT INTEGER PROPERTIES
NonTerminal Parser::_action_INSTDESC_from_IDENTIFIER_AT_INTEGER_PROPERTIES(
    const std::vector<GeneratorSymbolType> &
)
{
    return NonTerminal{ NonTerminalType::INSTDESC, NonTerminalValType{  } };
}

/// INSTDESC -> IDENTIFIER OPER AT INTEGER PROPERTIES
NonTerminal Parser::_action_INSTDESC_from_IDENTIFIER_OPER_AT_INTEGER_PROPERTIES(
    const std::vector<GeneratorSymbolType> &
)
{
    return NonTerminal{ NonTerminalType::INSTDESC, NonTerminalValType{  } };
}

/// INSTDESC -> IDENTIFIER OPER COMMA OPER AT INTEGER PROPERTIES
NonTerminal
Parser::_action_INSTDESC_from_IDENTIFIER_OPER_COMMA_OPER_AT_INTEGER_PROPERTIES(
    const std::vector<GeneratorSymbolType> &
)
{
    return NonTerminal{ NonTerminalType::INSTDESC, NonTerminalValType{  } };
}

/// OPER -> A
NonTerminal Parser::_action_OPER_from_A(
    const std::vector<GeneratorSymbolType> &
)
{
    return NonTerminal{ NonTerminalType::OPER, NonTerminalValType{  } };
}

/// OPER -> REGISTER
NonTerminal Parser::_action_OPER_from_REGISTER(
    const std::vector<GeneratorSymbolType> &
)
{
    return NonTerminal{ NonTerminalType::OPER, NonTerminalValType{  } };
}

/// OPER -> REG_MEMADDR
NonTerminal Parser::_action_OPER_from_REG_MEMADDR(
    const std::vector<GeneratorSymbolType> &
)
{
    return NonTerminal{ NonTerminalType::OPER, NonTerminalValType{  } };
}

/// OPER -> MEMADDR
NonTerminal Parser::_action_OPER_from_MEMADDR(
    const std::vector<GeneratorSymbolType> &
)
{
    return NonTerminal{ NonTerminalType::OPER, NonTerminalValType{  } };
}

/// OPER -> IMMED
NonTerminal Parser::_action_OPER_from_IMMED(
    const std::vector<GeneratorSymbolType> &
)
{
    return NonTerminal{ NonTerminalType::OPER, NonTerminalValType{  } };
}

/// PROPERTIES -> PROPERTIES PROPERTY
NonTerminal Parser::_action_PROPERTIES_from_PROPERTIES_PROPERTY(
    const std::vector<GeneratorSymbolType> &
)
{
    return NonTerminal{ NonTerminalType::PROPERTIES, NonTerminalValType{  } };
}

/// PROPERTIES -> ε
NonTerminal Parser::_action_PROPERTIES_from_(
    const std::vector<GeneratorSymbolType> &
)
{
    return NonTerminal{ NonTerminalType::PROPERTIES, NonTerminalValType{  } };
}

/// PROPERTY -> IDENTIFIER
NonTerminal Parser::_action_PROPERTY_from_IDENTIFIER(
    const std::vector<GeneratorSymbolType> &
)
{
    return NonTerminal{ NonTerminalType::PROPERTY, NonTerminalValType{  } };
}

/// MICROPROGS -> MICROPROGS MICROPROG
NonTerminal Parser::_action_MICROPROGS_from_MICROPROGS_MICROPROG(
    const std::vector<GeneratorSymbolType> &
)
{
    return NonTerminal{ NonTerminalType::MICROPROGS, NonTerminalValType{  } };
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
    const std::vector<GeneratorSymbolType> &
)
{
    return NonTerminal{
        NonTerminalType::SIGNAL,
        std::get<std::string>(std::get<Terminal>(std::move(arg.at(0))).val)
    };
}
}
