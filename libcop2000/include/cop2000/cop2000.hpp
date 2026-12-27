#ifndef COP2000_COP2000_HPP_INCLUDED
#define COP2000_COP2000_HPP_INCLUDED

#include <array>
#include <bitset>
#include <cstdint>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace COP2000Sim
{
constexpr unsigned OPCODE_SIZE = 64;

enum class OperandType {
    NONE,
    A,
    REGISTER,
    REGISTER_MEMADDR,
    IMMED,
    MEMADDR
};

// the bitfields follow real-world logic (i.e. true -> high, false -> low)
struct Signal : std::bitset<24> {
    using std::bitset<24>::bitset;

    Signal() : std::bitset<24>::bitset()
    {
        set();
    }

#define DEFINE_SIGNAL(name, pos) \
    bool name() const { return test((pos)); } \
    void name(bool val) { set((pos), val); }
    DEFINE_SIGNAL(xrd  , 23);   // external device read
    DEFINE_SIGNAL(emwr , 22);  // allow write to EM
    DEFINE_SIGNAL(emrd , 21);  // allow read from EM
    DEFINE_SIGNAL(pcoe , 20);  // address bus will read from PC
    DEFINE_SIGNAL(emen , 19);  // connect EM to data bus
    DEFINE_SIGNAL(iren , 18);  // allow write to uPC & IR
    DEFINE_SIGNAL(eint , 17);  // clear interrupt status
    DEFINE_SIGNAL(elp  , 16);   // allow write to PC
    DEFINE_SIGNAL(maren, 15); // allow write to MAR
    DEFINE_SIGNAL(maroe, 14); // address bus will read from MAR
    DEFINE_SIGNAL(outen, 13); // data bus will read from OUT
    DEFINE_SIGNAL(sten , 12);  // data bus will read from ST
    DEFINE_SIGNAL(rrd  , 11);   // data bus will read from R?
    DEFINE_SIGNAL(rwr  , 10);   // allow write to R?
    DEFINE_SIGNAL(cn   , 9);    // carry when calculating
    DEFINE_SIGNAL(fen  , 8);   // store flag into ALU when calculating
    DEFINE_SIGNAL(x2   , 7);    // with x1 & x0, decide which register to write
    DEFINE_SIGNAL(x1   , 6);
    DEFINE_SIGNAL(x0   , 5);
    DEFINE_SIGNAL(wen  , 4);   // allow write to W
    DEFINE_SIGNAL(aen  , 3);   // allow write to A
    DEFINE_SIGNAL(s2   , 2);    // with s1 & s0, decide ALU function
    DEFINE_SIGNAL(s1   , 1);
    DEFINE_SIGNAL(s0   , 0);
#undef DEFINE_SIGNAL

    // hides std::bitset::to_string
    std::string to_string() const;
};

struct MicroProgram {
    std::array<Signal, 4> signals;

    void reset()
    {
        for (auto &i : signals)
            i.reset();
    }

    void set()
    {
        for (auto &i : signals)
            i.set();
    }
};

struct Instruction {
    uint8_t byte;
    std::string mnemonic;
    std::string desc;
    OperandType srctype, dsttype;
    std::vector<std::string> attributes;
    MicroProgram microprogram;

    void reset()
    {
        byte = 0;
        mnemonic.clear();
        desc.clear();
        srctype = dsttype = OperandType::NONE;
        attributes.clear();
        microprogram.reset();
    }

    std::string to_string() const;
};
}

#endif // COP2000_COP2000_HPP_INCLUDED
