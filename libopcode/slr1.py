#!/usr/bin/env python3
# adopted from as/slr1.py
# WARNING: BADLY WRITTEN SCRIPT
# i added some documentation to ease reading (including me as well.......)
import collections
import pprint
import enum

class Generator:
    def __init__(self, name, e=None):
        self.name = name
        self.elements = e or []

    def __eq__(self, other):
        if not isinstance(other, Generator):
            return False

        return (self.name, self.elements) == (other.name, other.elements)

    def __str__(self):
        return f'{self.name} -> {' '.join(map(str, self.elements))}'

    __repr__ = __str__

    def add_element(self, e):
        self.elements.append(e)

    def get_element(self, i):
        return self.elements[i]

class NonTerminal:
    def __init__(self, name, gs=None):
        self.name = name
        self.generators = gs or []

    def __str__(self):
        return self.name

    __repr__ = __str__

    def __eq__(self, other):
        if not isinstance(other, NonTerminal):
            return False

        return (self.name, self.generators) == (other.name, other.generators)

    def add_generator(self, g):
        self.generators.append(g)

    def get_generator(self, i):
        return self.generators[i]

class GeneratorParseState:
    def __init__(self, pos, gen):
        self.position = pos
        self.generator = gen
        self.goto_id = 0

    def __str__(self):
        s = [f"{self.generator.name} ->"]
        for i, v in enumerate(self.generator.elements):
            if self.position == i:
                s.append(".")

            s.append(str(v))

        if self.position == len(self.generator.elements):
            s.append(".")
            s.append("(reduction)")
        else:
            s.append(f"(will goto {self.goto_id})")

        return f'{' '.join(s)}'

    __repr__ = __str__

    def __eq__(self, other):
        if not isinstance(other, GeneratorParseState):
            return False

        return (self.position, self.generator) == (other.position, other.generator)

    def gen_next_pos(self):
        r = type(self)(self.position, self.generator)
        r.position += 1
        return r

# a class to reorder states
orders=[]
class Order:
    def __init__(self):
        self.id = -1
    def __str__(self):return f'Order {self.id}'
    __repr__=__str__
    def __index__(self):return self.id

class State:
    def __init__(self, id, g=None, og=None):
        assert isinstance(id,Order)
        self.id = id
        self.gens = g or []
        self.orig_gens = og or []

    def __eq__(self, other):
        if not isinstance(other, State):
            return False

        # do not check id because only generators matter
        return self.gens == other.gens

@enum.global_enum
class Terminals(enum.Enum):
    IDENTIFIER = enum.auto()
    INTEGER = enum.auto()
    A = enum.auto()
    REGISTER = enum.auto()
    REG_MEMADDR = enum.auto()
    IMMED = enum.auto()
    MEMADDR = enum.auto()
    AT = enum.auto()
    LEFT_BRACKET = enum.auto()
    RIGHT_BRACKET = enum.auto()
    SEMICOLON = enum.auto()
    COMMA = enum.auto()
    EOF = enum.auto()

S = NonTerminal("S")
INSTS = NonTerminal("INSTS")
INST = NonTerminal("INST")
INSTDESC = NonTerminal("INSTDESC")
OPER = NonTerminal("OPER")
PROPERTIES = NonTerminal("PROPERTIES")
PROPERTY = NonTerminal("PROPERTY")
MICROPROGS = NonTerminal("MICROPROGS")
MICROPROG = NonTerminal("MICROPROG")
SIGNALS = NonTerminal("SIGNALS")
SIGNAL = NonTerminal("SIGNAL")

non_terminals = [
    S,INSTS,INST,INSTDESC,OPER,PROPERTIES,PROPERTY,MICROPROGS,MICROPROG,SIGNALS,SIGNAL
]

S.add_generator(Generator("S", [INSTS]))
INSTS.add_generator(Generator("INSTS", [INSTS, INST]))
INSTS.add_generator(Generator("INSTS", []))
INST.add_generator(Generator("INST", [INSTDESC, LEFT_BRACKET, MICROPROGS, RIGHT_BRACKET, SEMICOLON]))
INSTDESC.add_generator(Generator("INSTDESC", [IDENTIFIER, AT, INTEGER, PROPERTIES]))
INSTDESC.add_generator(Generator("INSTDESC", [IDENTIFIER, OPER, AT, INTEGER, PROPERTIES]))
INSTDESC.add_generator(Generator("INSTDESC", [IDENTIFIER, OPER, COMMA, OPER, AT, INTEGER, PROPERTIES]))
OPER.add_generator(Generator("OPER", [A]))
OPER.add_generator(Generator("OPER", [REGISTER]))
OPER.add_generator(Generator("OPER", [REG_MEMADDR]))
OPER.add_generator(Generator("OPER", [MEMADDR]))
OPER.add_generator(Generator("OPER", [IMMED]))
PROPERTIES.add_generator(Generator("PROPERTIES", [PROPERTIES, PROPERTY]))
PROPERTIES.add_generator(Generator("PROPERTIES", []))
PROPERTY.add_generator(Generator("PROPERTY", [IDENTIFIER]))
MICROPROGS.add_generator(Generator("MICROPROGS", [MICROPROGS, MICROPROG]))
MICROPROGS.add_generator(Generator("MICROPROGS", []))
MICROPROG.add_generator(Generator("MICROPROG", [INTEGER, LEFT_BRACKET, SIGNALS, RIGHT_BRACKET, SEMICOLON]))
SIGNALS.add_generator(Generator("SIGNALS", [SIGNALS, SIGNAL]))
SIGNALS.add_generator(Generator("SIGNALS", []))
SIGNAL.add_generator(Generator("SIGNAL", [IDENTIFIER,SEMICOLON]))

# here, `None' means ε
def _first(nonterm):
    # terminal's FIRST is itself
    if isinstance(nonterm, Terminals):
        return [nonterm]
    ret = []
    while True:
        # repeat until its size do not grow
        retsiz=len(ret)
        for gen in nonterm.generators:
            e = collections.deque(gen.elements)
            # if it can expand to e, e will belong to its first
            if not e:
                if None not in ret:
                    ret.append(None)
            # find each symbol's first from left
            while e:
                sym = e.popleft()
                # if currently leftmost symbol is itself, check if it can be removed
                if sym is nonterm:
                    if None not in ret:
                        # no, stop
                        break
                    # yes
                    continue
                # if symbol is terminal, add it and stop
                if isinstance(e, Terminals):
                    if sym not in ret:
                        ret.append(sym)
                    break
                # first the nonterminal's FIRST
                f=_first(sym)
                sbreak=True
                if None in f:
                    # remove e from FIRST
                    f.remove(None)
                    sbreak=False
                # remove duplicates (not using set because symbols are unhashable)
                for tt in f:
                    if tt not in ret:
                        ret.append(tt)
                if sbreak:
                    break
        if len(ret)==retsiz:
            break
    return ret

first_cache={}
def first(nonterm):
    if (c:=first_cache.get(nonterm.name)) is not None:
        return c
    first_cache[nonterm.name]=_first(nonterm)
    return first_cache[nonterm.name]

def _follow(nonterm):
    # only nonterminals have follow
    if isinstance(nonterm, Terminals):
        raise TypeError

    # specifically treat start symbol: it can only follow EOF
    if nonterm is S:
        return [EOF]

    ret = []
    # find all occurrences of this nonterminal in generators
    for nt in non_terminals:
        # ... in the components
        for gen in nt.generators:
            # we are about to modify component list, so copy one
            e=gen.elements.copy()
            try:
                # find the nonterminal in the list
                idx=e.index(nonterm)
            except ValueError:
                # errr... not found
                continue
            while True:
                if idx==len(e)-1:
                    # it's the last item in the list, add its lefthand symbol's FOLLOW to its own FOLLOW
                    if nt is not nonterm:
                        # ... only if it's not itself (i.e. not A -> ... A)
                        for ff in _follow(nt):
                            if ff not in ret:
                                ret.append(ff)
                    break
                if isinstance(e[idx+1], Terminals):
                    # the symbol following it is a terminal, so just add it and stop
                    if e[idx+1] not in ret:
                        ret.append(e[idx+1])
                    break
                # now find the nonterminal's FIRST following it
                f=_first(e[idx+1])
                if None in f:
                    # the nonterminal can be removed
                    # remove e from FIRST
                    f.remove(None)
                    for ff in f:
                        if ff not in ret:
                            ret.append(ff)
                    # remove it, keep pointer in place
                    del e[idx+1]
                    idx-=1
                else:
                    # ... cannot be removed
                    # stop here
                    for ff in f:
                        if ff not in ret:
                            ret.append(ff)
                    break
    return ret

follow_cache={}
def follow(nonterm):
    if (c:=follow_cache.get(nonterm.name)) is not None:
        return c
    follow_cache[nonterm.name]=_follow(nonterm)
    return follow_cache[nonterm.name]

states = []
def get_closure(gs, ret):
    # if the generator is already in the return list, stop
    if gs in ret:
        return

    # if it has nothing (in fact equal to a reduction item), stop
    if not gs.generator.elements:
        return

    # if it is a reduction item, stop
    if gs.position == len(gs.generator.elements):
        return

    # get the nonterminal it will read (say it's N)
    sym = gs.generator.get_element(gs.position)

    # if it is a terminal, stop
    if isinstance(sym, Terminals):
        return

    for s in sym.generators:
        # now find N's closure at parse position 0
        n = GeneratorParseState(0, s)
        # ... but if it's already in the return list, stop
        if n in ret:
            continue

        ret.append(n)
        # recursively find
        get_closure(n, ret)

def gen_nonterminal():
    # queue's structure:
    # each state can read several symbols, leading to several new states,
    # so the queue saves every future state a parsed state created,
    # and each future state is expressed as a list of (parent state, id, symbol queue)
    # with 'parent state' as the symbol it read when at its parent state,
    # id as this state's id, and 'symbol queue' as the initial symbol-read
    # state queue its parent state created.
    # e.g. after parsing "A -> . b c" and "A -> . c c", we will create a list with
    # [
    #   [(A -> . b c, 1, [A -> b . c]), (A -> . c c, 2, [A -> c . c])]
    # ]
    # each dictionary will be a potential state, and if it already exists,
    # we discard it
    # we fetch generator parse statuses from the tuple's second element
    # and calculate their closures
    o=Order()
    queues = collections.deque([[]])
    queues[0].append(([], o, collections.deque([GeneratorParseState(0, S.get_generator(0))])))
    orders.append(o)
    del o

    while queues:
        q = queues.popleft()

        for parent_gs,my_id,gs_deque in q:
            new_state = []
            orig_gss=list(gs_deque)

            while gs_deque:
                gs = gs_deque.popleft()
                if gs not in new_state:
                    new_state.append(gs)
                    get_closure(gs, gs_deque)

            st = State(my_id, new_state,orig_gss)
            if st in states:
                for i in parent_gs:
                    i.goto_id = states[states.index(st)].id
                orders.remove(my_id)
                continue
            for i in parent_gs:
                i.goto_id = my_id
            states.append(st)
            nqueue = []

            for i in new_state:
                if i.position >= len(i.generator.elements):
                    continue
                has=False
                for aa in nqueue:
                    if (
                        aa[0] and
                        aa[0][0].position<len(aa[0][0].generator.elements) and
                        aa[0][0].generator.elements[aa[0][0].position]==i.generator.elements[i.position]
                    ):
                        aa[0].append(i)
                        aa[2].append(i.gen_next_pos())
                        has=True
                        break
                if not has:
                    o=Order()
                    orders.append(o)
                    nqueue.append(([i],o,collections.deque([i.gen_next_pos()])))

            queues.append(nqueue)

    for i,o in enumerate(orders):
        o.id=i

gen_nonterminal()
import itertools
symbs=list(i.name for i in itertools.chain(Terminals,non_terminals))
table=[
    ([
        None for _ in symbs
    ]) for i,_ in enumerate(states)
]
for s in states:
    for gs in s.gens:
        if (
            gs.generator.elements and
            gs.position < len(gs.generator.elements)
        ):
            if (table[s.id][symbs.index(gs.generator.elements[gs.position].name)] is not None and
            table[s.id][symbs.index(gs.generator.elements[gs.position].name)]!=f's{int(gs.goto_id)}'):
                print(table[s.id][symbs.index(gs.generator.elements[gs.position].name)],f's{int(gs.goto_id)}')
                raise Exception
            table[s.id][symbs.index(gs.generator.elements[gs.position].name)]=f's{int(gs.goto_id)}'
        else:
            for followsymb in follow(globals()[gs.generator.name]):
                followsymb=followsymb.name
                add_e=""
                if not gs.generator.elements:
                    add_e="ε"
                if gs.generator.name=='S':
                    if table[s.id][symbs.index(followsymb)] is not None and table[s.id][symbs.index(followsymb)]!='ACC':
                        raise Exception
                    table[s.id][symbs.index(followsymb)]='ACC'
                else:
                    if table[s.id][symbs.index(followsymb)] is not None and table[s.id][symbs.index(followsymb)]!='r{'+str(gs.generator)+add_e+'}':
                        print('ambiguity. choose one:')
                        print('1.',table[s.id][symbs.index(followsymb)])
                        print('2.','r{'+str(gs.generator)+add_e+'}')
                        match int(input()):
                            case 1:
                                pass
                            case 2:
                                table[s.id][symbs.index(followsymb)]='r{'+str(gs.generator)+add_e+'}'
                            case _:
                                raise Exception
                    else:
                        table[s.id][symbs.index(followsymb)]='r{'+str(gs.generator)+add_e+'}'
def gen_func_name(s):
    s=s.replace(' -> ','_from_')
    s=s.replace(' ','_')
    return s
import sys
with open('parser_data.cpp','w') as f:
    print('#include "parser.hpp"',file=f)
    print(file=f)
    print(f'const std::array<std::array<Action, {len(Terminals)}>, {len(orders)}> Parser::ACTION{{{{',file=f)
    for i,t in enumerate(table):
        print('    {{','//','state',i,file=f)
        for s,v in enumerate(t[:len(list(itertools.chain(Terminals)))]):
            if not v:
                print('        {','ActionType::ERROR,','ActionDataType{  }','},',file=f)
            elif v[0]=='s':
                print('        {','ActionType::SHIFT,',f'{v[1:]}u','},',file=f)
            elif v[0]=='r':
                v=v[2:-1]
                g=[]
                targ,_,comp=v.partition(' -> ')
                if v[-1]!='ε':
                    for c in comp.split(' '):
                        if eval(c) in Terminals:
                            g.append(f'TerminalType::{c}')
                        else:
                            g.append(f'NonTerminalType::{c}')
                print('        {','ActionType::REDUCTION,',f'Generator{{ NonTerminalType::{targ},','{',', '.join(g),f'}}, &Parser::_action_{gen_func_name(v.rstrip('ε'))} }}','},',file=f)
            elif v=='ACC':
                print('        {','ActionType::ACCEPT,','ActionDataType{  }','},',file=f)
        print('    }},',file=f)
    print('}};',file=f)
    print(file=f)
    print(f'const std::array<std::array<Action, {len(non_terminals)}>, {len(orders)}> Parser::GOTO{{{{',file=f)
    for i,t in enumerate(table):
        print('    {{','//','state',i,file=f)
        for s,v in enumerate(t[len(list(itertools.chain(Terminals))):]):
            if not v:
                print('        {','ActionType::ERROR,','ActionDataType{  }','},',file=f)
            elif v[0]=='s':
                print('        {','ActionType::SHIFT,',f'{v[1:]}u','},',file=f)
        print('    }},',file=f)
    print('}};',file=f)
with open('action_cb.cpp','w') as f:
    print('#include "parser.hpp"',file=f)
    print(file=f)
    for i in non_terminals:
        for v in i.generators:
            print(f'''\
/// {str(v)}{"ε" if not v.elements else ""}
NonTerminal Parser::_action_{gen_func_name(str(v))}(
    const std::vector<GeneratorSymbolType> &
)
{{
    return NonTerminal{{ NonTerminalType::{i.name}, NonTerminalValType{{  }} }};
}}
''',file=f)
with open('action_cb.inl','w') as f:
    print('// this will be included in the `Parser` class definition',file=f)
    print(file=f)
    print(f'static const std::array<std::array<Action, {len(Terminals)}>, {len(orders)}> ACTION;',file=f)
    print(f'static const std::array<std::array<Action, {len(non_terminals)}>, {len(orders)}> GOTO;',file=f)
    print(file=f)
    for i in non_terminals:
        for v in i.generators:
            print(f'NonTerminal _action_{gen_func_name(str(v))}(const std::vector<GeneratorSymbolType> &);',file=f)
