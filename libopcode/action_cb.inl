// this will be included in the `Parser` class definition

static const std::array<std::array<Action, 13>, 37> ACTION;
static const std::array<std::array<Action, 11>, 37> GOTO;

NonTerminal _action_S_from_INSTS(std::vector<GeneratorSymbolType> &);
NonTerminal _action_INSTS_from_INSTS_INST(std::vector<GeneratorSymbolType> &);
NonTerminal _action_INSTS_from_(std::vector<GeneratorSymbolType> &);
NonTerminal _action_INST_from_INSTDESC_LEFT_BRACKET_MICROPROGS_RIGHT_BRACKET_SEMICOLON(std::vector<GeneratorSymbolType> &);
NonTerminal _action_INSTDESC_from_IDENTIFIER_AT_INTEGER_PROPERTIES(std::vector<GeneratorSymbolType> &);
NonTerminal _action_INSTDESC_from_IDENTIFIER_OPER_AT_INTEGER_PROPERTIES(std::vector<GeneratorSymbolType> &);
NonTerminal _action_INSTDESC_from_IDENTIFIER_OPER_COMMA_OPER_AT_INTEGER_PROPERTIES(std::vector<GeneratorSymbolType> &);
NonTerminal _action_OPER_from_A(std::vector<GeneratorSymbolType> &);
NonTerminal _action_OPER_from_REGISTER(std::vector<GeneratorSymbolType> &);
NonTerminal _action_OPER_from_REG_MEMADDR(std::vector<GeneratorSymbolType> &);
NonTerminal _action_OPER_from_MEMADDR(std::vector<GeneratorSymbolType> &);
NonTerminal _action_OPER_from_IMMED(std::vector<GeneratorSymbolType> &);
NonTerminal _action_PROPERTIES_from_PROPERTIES_PROPERTY(std::vector<GeneratorSymbolType> &);
NonTerminal _action_PROPERTIES_from_(std::vector<GeneratorSymbolType> &);
NonTerminal _action_PROPERTY_from_IDENTIFIER(std::vector<GeneratorSymbolType> &);
NonTerminal _action_MICROPROGS_from_MICROPROGS_MICROPROG(std::vector<GeneratorSymbolType> &);
NonTerminal _action_MICROPROGS_from_(std::vector<GeneratorSymbolType> &);
NonTerminal _action_MICROPROG_from_INTEGER_LEFT_BRACKET_SIGNALS_RIGHT_BRACKET_SEMICOLON(std::vector<GeneratorSymbolType> &);
NonTerminal _action_SIGNALS_from_SIGNALS_SIGNAL(std::vector<GeneratorSymbolType> &);
NonTerminal _action_SIGNALS_from_(std::vector<GeneratorSymbolType> &);
NonTerminal _action_SIGNAL_from_IDENTIFIER_SEMICOLON(std::vector<GeneratorSymbolType> &);
