#!/usr/bin/env python3
# WARNING: BADLY WRITTEN SCRIPT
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

class State:
    def __init__(self, id, g=None, og=None):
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
    EQU = enum.auto()
    R0 = enum.auto()
    R1 = enum.auto()
    R2 = enum.auto()
    R3 = enum.auto()
    AT_R0 = enum.auto()
    AT_R1 = enum.auto()
    AT_R2 = enum.auto()
    AT_R3 = enum.auto()
    DB = enum.auto()
    ORG = enum.auto()
    END = enum.auto()
    IF = enum.auto()
    ELSE = enum.auto()
    ENDIF = enum.auto()
    HASH = enum.auto()
    COLON = enum.auto()
    COMMA = enum.auto()
    EXCLAMATION = enum.auto()
    ASTERISK = enum.auto()
    SOLIDUS = enum.auto()
    PLUS = enum.auto()
    CIRCUMFLEX = enum.auto()
    AMPERSAND = enum.auto()
    VERTICAL_BAR = enum.auto()
    LESS_THAN = enum.auto()
    GREATER_THAN = enum.auto()
    PERCENT = enum.auto()
    LEFT_PAREN = enum.auto()
    RIGHT_PAREN = enum.auto()
    DASH = enum.auto()
    DOLLAR = enum.auto()
    STRING = enum.auto()
    NEWLINE = enum.auto()

S = NonTerminal("S")
PROG = NonTerminal("PROG")
INST = NonTerminal("INST")
LABEL = NonTerminal("LABEL")
INNERINST = NonTerminal("INNERINST")
SINST = NonTerminal("SINST")
GINST = NonTerminal("GINST")
IFPROG = NonTerminal("IFPROG")
OPER = NonTerminal("OPER")
EXPR = NonTerminal("EXPR")
OREXPR = NonTerminal("OREXPR")
XOREXPR = NonTerminal("XOREXPR")
ANDEXPR = NonTerminal("ANDEXPR")
SHIFTEXPR = NonTerminal("SHIFTEXPR")
ADDEXPR = NonTerminal("ADDEXPR")
MULEXPR = NonTerminal("MULEXPR")
NOTEXPR = NonTerminal("NOTEXPR")

non_terminals = [
    S, PROG, INST, LABEL, INNERINST, SINST, GINST, IFPROG, OPER, EXPR, OREXPR, XOREXPR,
    ANDEXPR, SHIFTEXPR, ADDEXPR, MULEXPR, NOTEXPR
]

S.add_generator(Generator("S", [PROG]))
PROG.add_generator(Generator("PROG", [PROG, INST]))
PROG.add_generator(Generator("PROG", []))
INST.add_generator(Generator("INST", [LABEL, INNERINST, NEWLINE]))
LABEL.add_generator(Generator("LABEL", [LABEL, IDENTIFIER, COLON]))
LABEL.add_generator(Generator("LABEL", []))
INNERINST.add_generator(Generator("INNERINST", [SINST]))
INNERINST.add_generator(Generator("INNERINST", [GINST]))
INNERINST.add_generator(Generator("INNERINST", []))
SINST.add_generator(Generator("SINST", [IDENTIFIER, EQU, EXPR]))
SINST.add_generator(Generator("SINST", [END]))
SINST.add_generator(Generator("SINST", [IFPROG]))
SINST.add_generator(Generator("SINST", [DB, EXPR]))
SINST.add_generator(Generator("SINST", [ORG, EXPR]))
GINST.add_generator(Generator("GINST", [IDENTIFIER]))
GINST.add_generator(Generator("GINST", [IDENTIFIER, OPER]))
GINST.add_generator(Generator("GINST", [IDENTIFIER, OPER, COMMA, OPER]))
IFPROG.add_generator(Generator("IFPROG", [IF, EXPR, NEWLINE, PROG, ENDIF]))
IFPROG.add_generator(Generator("IFPROG", [IF, EXPR, NEWLINE, PROG, ELSE, NEWLINE, PROG, ENDIF]))
OPER.add_generator(Generator("OPER", [A]))
OPER.add_generator(Generator("OPER", [R0]))
OPER.add_generator(Generator("OPER", [R1]))
OPER.add_generator(Generator("OPER", [R2]))
OPER.add_generator(Generator("OPER", [R3]))
OPER.add_generator(Generator("OPER", [AT_R0]))
OPER.add_generator(Generator("OPER", [AT_R1]))
OPER.add_generator(Generator("OPER", [AT_R2]))
OPER.add_generator(Generator("OPER", [AT_R3]))
OPER.add_generator(Generator("OPER", [HASH, EXPR]))
OPER.add_generator(Generator("OPER", [EXPR]))
EXPR.add_generator(Generator("EXPR", [EXPR, VERTICAL_BAR, OREXPR]))
EXPR.add_generator(Generator("EXPR", [OREXPR]))
OREXPR.add_generator(Generator("OREXPR", [OREXPR, CIRCUMFLEX, XOREXPR]))
OREXPR.add_generator(Generator("OREXPR", [XOREXPR]))
XOREXPR.add_generator(Generator("XOREXPR", [XOREXPR, AMPERSAND, ANDEXPR]))
XOREXPR.add_generator(Generator("XOREXPR", [ANDEXPR]))
ANDEXPR.add_generator(Generator("ANDEXPR", [ANDEXPR, LESS_THAN, SHIFTEXPR]))
ANDEXPR.add_generator(Generator("ANDEXPR", [ANDEXPR, GREATER_THAN, SHIFTEXPR]))
ANDEXPR.add_generator(Generator("ANDEXPR", [SHIFTEXPR]))
SHIFTEXPR.add_generator(Generator("SHIFTEXPR", [SHIFTEXPR, PLUS, ADDEXPR]))
SHIFTEXPR.add_generator(Generator("SHIFTEXPR", [SHIFTEXPR, DASH, ADDEXPR]))
SHIFTEXPR.add_generator(Generator("SHIFTEXPR", [ADDEXPR]))
ADDEXPR.add_generator(Generator("ADDEXPR", [ADDEXPR, ASTERISK, MULEXPR]))
ADDEXPR.add_generator(Generator("ADDEXPR", [ADDEXPR, SOLIDUS, MULEXPR]))
ADDEXPR.add_generator(Generator("ADDEXPR", [ADDEXPR, PERCENT, MULEXPR]))
ADDEXPR.add_generator(Generator("ADDEXPR", [MULEXPR]))
MULEXPR.add_generator(Generator("MULEXPR", [EXCLAMATION, MULEXPR]))
MULEXPR.add_generator(Generator("MULEXPR", [DASH, MULEXPR]))
MULEXPR.add_generator(Generator("MULEXPR", [PLUS, MULEXPR]))
MULEXPR.add_generator(Generator("MULEXPR", [NOTEXPR]))
NOTEXPR.add_generator(Generator("NOTEXPR", [LEFT_PAREN, EXPR, RIGHT_PAREN]))
NOTEXPR.add_generator(Generator("NOTEXPR", [DOLLAR]))
NOTEXPR.add_generator(Generator("NOTEXPR", [INTEGER]))
NOTEXPR.add_generator(Generator("NOTEXPR", [STRING]))
NOTEXPR.add_generator(Generator("NOTEXPR", [IDENTIFIER]))

# here, `None' means ε
def first(nonterm):
    if isinstance(nonterm, Terminals):
        return [nonterm]
    ret = []
    while True:
        retsiz=len(ret)
        for gen in nonterm.generators:
            e = collections.deque(gen.elements)
            if not e:
                if None not in ret:
                    ret.append(None)
            while e:
                sym = e.popleft()
                if sym is nonterm:
                    if None not in ret:
                        break
                    continue
                if isinstance(e, Terminals):
                    if sym not in ret:
                        ret.append(sym)
                    break
                f=first(sym)
                if None in f:
                    f.remove(None)
                    for tt in f:
                        if tt not in ret:
                            ret.append(tt)
                else:
                    for tt in f:
                        if tt not in ret:
                            ret.append(tt)
                    break
        if len(ret)==retsiz:
            break
    return ret

# here, `...' (aka `Ellipsis') means EOF
def follow(nonterm):
    if isinstance(nonterm, Terminals):
        raise TypeError

    if nonterm is S:
        return [...]

    ret = []
    for nt in non_terminals:
        for gen in nt.generators:
            e=gen.elements.copy()
            try:
                idx=e.index(nonterm)
            except ValueError:
                continue
            while True:
                if idx==len(e)-1:
                    if nt is not nonterm:
                        for ff in follow(nt):
                            if ff not in ret:
                                ret.append(ff)
                    break
                if isinstance(e[idx+1], Terminals):
                    if e[idx+1] not in ret:
                        ret.append(e[idx+1])
                    break
                f=first(e[idx+1])
                if None in f:
                    f.remove(None)
                    for ff in f:
                        if ff not in ret:
                            ret.append(ff)
                    del e[idx+1]
                    idx-=1
                else:
                    for ff in f:
                        if ff not in ret:
                            ret.append(ff)
                    break
    return ret

states = []
def get_closure(gs, ret):
    if gs in ret:
        return

    if not gs.generator.elements:
        return

    if gs.position == len(gs.generator.elements):
        return

    sym = gs.generator.get_element(gs.position)
    if isinstance(sym, Terminals):
        return

    for s in sym.generators:
        n = GeneratorParseState(0, s)
        if n in ret:
            continue

        ret.append(n)
        get_closure(n, ret)

orders=[]
class Order:
    def __init__(self):
        self.id = -1
    def __str__(self):return f'Order {self.id}'
    __repr__=__str__
    def __index__(self):return self.id

def gen_nonterminal():
    o=Order()
    queues = collections.deque([{}])
    queues[0].setdefault(
        None,
        (o, collections.deque())
    )[1].append(
        GeneratorParseState(0, S.get_generator(0))
    )
    orders.append(o)
    del o

    while queues:
        q = queues.popleft()

        for sym,(my_id,gs_deque) in q.items():
            new_state = []
            orig_gss=list(gs_deque)

            while gs_deque:
                gs = gs_deque.popleft()
                if gs not in new_state:
                    new_state.append(gs)
                    get_closure(gs, gs_deque)

            st = State(my_id, new_state,orig_gss)
            if st in states:
                orders.remove(my_id)
                continue

            states.append(st)
            nqueue = {}

            for i in new_state:
                if i.position < len(i.generator.elements):
                    if nqueue.get(i.generator.get_element(i.position).name) is None:
                        o=Order()
                        orders.append(o)
                        nqueue[i.generator.get_element(i.position).name] = (o,collections.deque())
                    i.goto_id=nqueue[i.generator.get_element(i.position).name][0]
                    nqueue[i.generator.get_element(i.position).name][1].append(i.gen_next_pos())

            queues.append(nqueue)

    for i,o in enumerate(orders):
        o.id=i
    for i in states:
        new_state=[]
        gs_deque=collections.deque(i.orig_gens)
        while gs_deque:
            gs = gs_deque.popleft()
            if gs not in new_state:
                new_state.append(gs)
                get_closure(gs, gs_deque)
        nqueue={}
        for ss in new_state:
            if ss.position < len(ss.generator.elements):
                oooo,mmmm=nqueue.setdefault(ss.generator.get_element(ss.position).name,(collections.deque(),collections.deque()))
                oooo.append(ss)
                mmmm.append(ss.gen_next_pos())
        for sym,(orig_gss,gs_deque) in nqueue.items():
            new_state=[]
            while gs_deque:
                gs = gs_deque.popleft()
                if gs not in new_state:
                    new_state.append(gs)
                    get_closure(gs, gs_deque)
            stid=states[states.index(State(None,new_state))].id
            for cc in orig_gss:
                i.gens[i.gens.index(cc)].goto_id=stid

gen_nonterminal()
import itertools
from types import SimpleNamespace as namespace
symbs=list(i.name for i in itertools.chain(Terminals,[namespace(name='EOF')],non_terminals))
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
                if followsymb is ...:
                    followsymb='EOF'
                else:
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
                        raise Exception
                    table[s.id][symbs.index(followsymb)]='r{'+str(gs.generator)+add_e+'}'
with open('action.cpp','w') as f:
    for i,t in enumerate(table):
        print('{{','//','state',i,file=f)
        for s,v in enumerate(t[:len(list(itertools.chain(Terminals,[namespace(name='EOF')])))]):
            if not v:
                print('{','ActionType::ERROR,','ActionDataType{  }','},',file=f)
            elif v[0]=='s':
                print('{','ActionType::SHIFT,',f'{v[1:]}u','},',file=f)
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
                print('{','ActionType::REDUCTION,',f'Generator{{ NonTerminalType::{targ},','{',', '.join(g),'} }','},',file=f)
            elif v=='ACC':
                print('{','ActionType::ACCEPT,','ActionDataType{  }','},',file=f)
        print('}},',file=f)
print('-------------------------')
with open('goto.cpp','w') as f:
    for i,t in enumerate(table):
        print('{{','//','state',i,file=f)
        for s,v in enumerate(t[len(list(itertools.chain(Terminals,[namespace(name='EOF')]))):]):
            if not v:
                print('{','ActionType::ERROR,','ActionDataType{  }','},',file=f)
            elif v[0]=='s':
                print('{','ActionType::SHIFT,',f'{v[1:]}u','},',file=f)
        print('}},',file=f)
##import csv
##with open('lr0.csv','w',newline='') as cf:
##    w=csv.writer(cf)
##    w.writerow(symbs)
##    w.writerows(table)
