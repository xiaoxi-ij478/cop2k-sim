#ifndef COP2K_H_INCLUDED
#define COP2K_H_INCLUDED

namespace COP2K
{
    enum class OperandType : unsigned char {
        NONE,
        REG_A,
        REG,
        REGADDR,
        IMMED,
        MEMADDR
    };

    // DO NOT MODIFY
    // THIS IS DEFINED IN ORDER BY THE MACHINE
    enum class CalcTypes : uint8_t {
        ADD,
        SUB,
        OR,
        AND,
        CARRY_ADD,
        CARRY_SUB,
        NOT,
        DIRECT_A
    };

    enum class DBusReaderType {
        MAR,
        OUT,
        ST,
        PC,
        A,
        W,
        REG,
        EM
    };

    enum class DBusWriterType {
        NONE,
        IN,
        IA,
        ST,
        PC,
        D,
        L,
        R,
        REG,
        EM,
        MANUAL
    };

    enum class ABusReaderType {
        EM
    };

    enum class ABusWriterType {
        NONE,
        PC,
        MAR
    };

    enum class IBusReaderType {
        UPC,
        IR
    };

    enum class IBusWriterType {
        NONE,
        EM,
        INTERRUPT
    };

    enum class FlagNames {
        S0,
        S1,
        S2,
        AWN,
        WEN,
        X0,
        X1,
        X2,
        FEN,
        CN,
        RWR,
        RRD,
        STEN,
        OUTEN,
        MAROE,
        MAREN,
        ELP,
        EINT,
        IREN,
        EMEN,
        PCOE,
        EMRD,
        EMWR,
        XRD,
        IREQ,
        IACK,
        SA,
        SB,
        // special flags
        MACHINE_MANUAL_DBUS,
        MACHINE_RUNNING_MANUALLY,
        MACHINE_HALT,
        // ALU status flag
        ALU_CY,
        ALU_Z
    };

    enum class RegisterNames {
        L,
        D,
        R,
        R0,
        R1,
        R2,
        R3,
        UPC,
        PC,
        MAR,
        IA,
        ST,
        IN,
        OUT,
        IR,
        A,
        W,
        // special registers
        MACHINE_MANUAL_DBUS_INPUT
    };

    enum class COP2KCallbackType {
        FLAG_GET,
        FLAG_SET,
        REGISTER_GET,
        REGISTER_SET,
        DBUS_GET,
        DBUS_SET,
        IBUS_GET,
        IBUS_SET,
        ABUS_GET,
        ABUS_SET,
        MEMORY_GET,
        MEMORY_SET,
        MICRO_PROGRAM_MEMORY_GET,
        MICRO_PROGRAM_MEMORY_SET,
        INSTRUCTION_EXECUTE,
        MICRO_PROGRAM_EXECUTE
    };

    class Register
    {
        public:
            Register(uint8_t val = 0);

            uint8_t get() const;
            void set(uint8_t new_val);

        private:
            uint8_t val;
    };

    class Flag
    {
        public:
            Flag(bool val = false);

            bool get() const;
            void pos();
            void neg();
            void set(bool new_val);

        private:
            bool val;
    };

    class ALU
    {
        public:
            ALU();

            // L, D, R
            std::tuple<uint8_t, uint8_t, uint8_t> calc(uint8_t A, uint8_t W);

            CalcTypes get_calc_type() const;
            void set_calc_type(CalcTypes val);
            bool get_flag(FlagNames flag) const;
            void set_flag(FlagNames flag, bool val);
            void pos_flag(FlagNames flag);
            void neg_flag(FlagNames flag);

        private:
            Flag cy;
            Flag z;
            Flag cn;
            Flag fen;
            CalcTypes calc_type;
    };

    /* ReaderType means "read from bus"
     * WriterType means "write to bus"
     *
     * note that we do not include function definitions here,
     * because bus is intended to be used in private
     * instead we use extern template<> in implementation
     */
    template<typename ReaderType, typename WriterType>
    class _Bus
    {
        public:
            bool has_writer() const;
            bool has_reader() const;
            WriterType get_writer() const;
            const std::vector<ReaderType> &get_reader() const;
            void set_writer(WriterType val);
            void add_reader(ReaderType val);
            void clear_writer();
            void clear_reader();
            uint8_t get_data() const;
            void set_data(uint8_t val);

        private:
            std::vector<ReaderType> reader;
            WriterType writer;
            uint8_t data;
    };

    struct DBus : _Bus<DBusReaderType, DBusWriterType> {};
    struct ABus : _Bus<ABusReaderType, ABusWriterType> {};
    struct IBus : _Bus<IBusReaderType, IBusWriterType> {};

    constexpr unsigned MEMORY_SIZE = 256;
    class Memory
    {
        public:
            uint8_t get_addr() const;
            void set_addr(uint8_t val);
            uint8_t get_data() const;
            uint8_t get_data(uint8_t actaddr) const;
            void set_data(uint8_t val);
            void set_data(uint8_t actaddr, uint8_t val);
            void clear();

        private:
            std::array<uint8_t, MEMORY_SIZE> mem;
            uint8_t addr;
    };

    // *INDENT-OFF*
    using COP2KCallbackArg = std::variant<
        std::pair<RegisterNames, uint8_t>,   // register r/w
        std::pair<FlagNames, bool>,          // flag r/w
        std::pair<DBusReaderType, uint8_t>,  // dbus r
        std::pair<DBusWriterType, uint8_t>,  // dbus w
        std::pair<IBusReaderType, uint8_t>,  // ibus r
        std::pair<IBusWriterType, uint8_t>,  // ibus w
        std::pair<ABusReaderType, uint8_t>,  // abus r
        std::pair<ABusWriterType, uint8_t>,  // abus w
        std::pair<uint8_t, uint8_t>,         // em r/w
        std::pair<uint8_t, std::bitset<24>>, // um r/w
        Instruction,                         // instruction execute
        Signals                              // micro program execute
    >;
    // *INDENT-ON*

    class COP2K
    {
        public:
            COP2K(
                std::function<void(COP2K &, COP2KCallbackType)> callback = std::function()
            );

            void run_forever();
            void run_clock();
            void run_instruction();
            void trigger_interrupt();
            bool get_flag(FlagNames flag) const;
            void set_flag(FlagNames flag, bool val);
            void pos_flag(FlagNames flag);
            void neg_flag(FlagNames flag);
            uint8_t get_register(RegisterNames reg) const;
            void set_register(RegisterNames reg, uint8_t val);
            uint8_t get_em_data(uint8_t addr) const;
            void set_em_data(uint8_t addr, uint8_t val);
            void clear_em();
            const std::bitset<24> &get_um_data(uint8_t addr) const;
            void set_um_data(uint8_t addr, const std::bitset<24> &val);
            void set_um_data(uint8_t addr, unsigned bit_pos, bool val);
            void clear_um();
            const DBus &get_dbus() const;
            const ABus &get_abus() const;
            const IBus &get_ibus() const;
            void load_instruction(FILE *in);

        private:
            void update_alu();
            void get_control_signal();
            void set_bus_status();
            void modify_bus_data();

            Register l;
            Register d;
            Register r;
            Register r0;
            Register r1;
            Register r2;
            Register r3;

            // defined in Opcode
            // Register upc;
            // Register ir;
            Register pc;
            Register mar;
            Register ia;
            Register st;
            Register in;
            Register out;
            Register a
            Register w;

            // valid when FALSE
            Flag xrd;
            Flag emwr;
            Flag emrd;
            Flag pcoe;
            Flag emen;
            Flag iren;
            Flag eint;
            Flag elp;
            Flag maren;
            Flag maroe;
            Flag outen;
            Flag sten;
            Flag rrd;
            Flag rwr;
            // defined in ALU
            // Flag cn;
            // Flag fen;
            Flag x2;
            Flag x1;
            Flag x0;
            Flag wen;
            Flag aen;
            Flag s2;
            Flag s1;
            Flag s0;

            // valid when TRUE
            Flag sa;
            Flag sb;
            Flag ireq;
            Flag iack;

            Flag manual_dbus;
            Flag running_manually;
            Flag halt;

            Register manual_dbus_input;

            Opcode opcode;
            Memory em;
            MicroProgramMemory um;
            ALU alu;
            DBus dbus;
            ABus abus;
            IBus ibus;
            std::function<void(COP2K &, COP2KCallbackType)> callback;

    };
}
#endif // COP2K_H_INCLUDED
