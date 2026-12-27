// this will be included in the `Parser` class definition

static const std::array<std::array<Action, 13>, 37> ACTION;
static const std::array<std::array<Action, 11>, 37> GOTO;

NonTerminal _action_S_from_INSTS(const std::vector<GeneratorSymbolType> &);
NonTerminal _action_INSTS_from_INSTS_INST(const std::vector<GeneratorSymbolType> &);
NonTerminal _action_INSTS_from_(const std::vector<GeneratorSymbolType> &);
NonTerminal _action_INST_from_INSTDESC_LEFT_BRACKET_MICROPROGS_RIGHT_BRACKET_SEMICOLON(const std::vector<GeneratorSymbolType> &);
NonTerminal _action_INSTDESC_from_IDENTIFIER_AT_INTEGER_PROPERTIES(const std::vector<GeneratorSymbolType> &);
NonTerminal _action_INSTDESC_from_IDENTIFIER_OPER_AT_INTEGER_PROPERTIES(const std::vector<GeneratorSymbolType> &);
NonTerminal _action_INSTDESC_from_IDENTIFIER_OPER_COMMA_OPER_AT_INTEGER_PROPERTIES(const std::vector<GeneratorSymbolType> &);
NonTerminal _action_OPER_from_A(const std::vector<GeneratorSymbolType> &);
NonTerminal _action_OPER_from_REGISTER(const std::vector<GeneratorSymbolType> &);
NonTerminal _action_OPER_from_REG_MEMADDR(const std::vector<GeneratorSymbolType> &);
NonTerminal _action_OPER_from_MEMADDR(const std::vector<GeneratorSymbolType> &);
NonTerminal _action_OPER_from_IMMED(const std::vector<GeneratorSymbolType> &);
NonTerminal _action_PROPERTIES_from_PROPERTIES_PROPERTY(const std::vector<GeneratorSymbolType> &);
NonTerminal _action_PROPERTIES_from_(const std::vector<GeneratorSymbolType> &);
NonTerminal _action_PROPERTY_from_IDENTIFIER(const std::vector<GeneratorSymbolType> &);
NonTerminal _action_MICROPROGS_from_MICROPROGS_MICROPROG(const std::vector<GeneratorSymbolType> &);
NonTerminal _action_MICROPROGS_from_(const std::vector<GeneratorSymbolType> &);
NonTerminal _action_MICROPROG_from_INTEGER_LEFT_BRACKET_SIGNALS_RIGHT_BRACKET_SEMICOLON(const std::vector<GeneratorSymbolType> &);
NonTerminal _action_SIGNALS_from_SIGNALS_SIGNAL(const std::vector<GeneratorSymbolType> &);
NonTerminal _action_SIGNALS_from_(const std::vector<GeneratorSymbolType> &);
NonTerminal _action_SIGNAL_from_IDENTIFIER_SEMICOLON(const std::vector<GeneratorSymbolType> &);
