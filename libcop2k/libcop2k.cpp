#include "libopcode.hpp"
#include "libcop2k.hpp"

// helper macro for writing *_flag / *_register functions
// for set functions, new value variable must be named "val"
#define _GET_FLAG(flag, flagvar) \
    case FlagNames::flag: \
    return flagvar.get()

#define _FLAG_NOTFOUND() \
    default: \
    throw std::out_of_range("this flag is not supported here")

#define _SET_FLAG(flag, flagvar) \
    case FlagNames::flag: \
    flagvar.set(val); \
    break

#define _POS_FLAG(flag, flagvar) \
    case FlagNames::flag: \
    flagvar.pos(); \
    break

#define _NEG_FLAG(flag, flagvar) \
    case FlagNames::flag: \
    flagvar.neg(); \
    break

#define _GET_REGISTER(reg, regvar) \
    case RegisterNames::reg: \
    return regvar.get()

#define _SET_REGISTER(reg, regvar) \
    case RegisterNames::reg: \
    regvar.set(val); \
    break

#define _REGISTER_NOTFOUND() \
    default: \
    throw std::out_of_range("this register is not supported here")

namespace COP2K
{
    Register::Register(uint8_t val) : val(val) {}

    uint8_t Register::get() const
    {
        return val;
    }

    void Register::set(uint8_t new_val)
    {
        val = new_val;
    }

    Flag::Flag(bool val) : val(val) {}

    bool Flag::get() const
    {
        return val;
    }

    void Flag::pos()
    {
        val = true;
    }

    void Flag::neg()
    {
        val = false;
    }

    void Flag::set(bool new_val)
    {
        val = new_val;
    }

    ALU::ALU() : cy(false), z(false), cn(true), z(true) {}

    void ALU::set_calc_type(CalcTypes val)
    {
        calc_type = val;
    }

    CalcTypes ALU::get_calc_type() const
    {
        return calc_type;
    }

    bool ALU::get_flag(FlagNames flag) const
    {
        switch (flag) {
                _GET_FLAG(ALU_CY, cy);
                _GET_FLAG(ALU_Z, z);
                _GET_FLAG(CN, cn);
                _GET_FLAG(FEN, fen);
                _FLAG_NOTFOUND();
        }
    }

    void ALU::set_flag(FlagNames flag, bool val)
    {
        switch (flag) {
                _SET_FLAG(ALU_CY, cy);
                _SET_FLAG(ALU_Z, z);
                _SET_FLAG(CN, cn);
                _SET_FLAG(FEN, fen);
                _FLAG_NOTFOUND();
        }
    }

    void ALU::pos_flag(FlagNames flag)
    {
        switch (flag) {
                _POS_FLAG(ALU_CY, cy);
                _POS_FLAG(ALU_Z, z);
                _POS_FLAG(CN, cn);
                _POS_FLAG(FEN, fen);
                _FLAG_NOTFOUND();
        }
    }

    void ALU::neg_flag(FlagNames flag)
    {
        switch (flag) {
                _NEG_FLAG(ALU_CY, cy);
                _NEG_FLAG(ALU_Z, z);
                _NEG_FLAG(CN, cn);
                _NEG_FLAG(FEN, fen);
                _FLAG_NOTFOUND();
        }
    }

    std::tuple<uint8_t, uint8_t, uint8_t> ALU::calc(uint8_t A, uint8_t W)
    {
        int result = 0; // must use `int` to test overflow

        switch (calc_type) {
            case CalcTypes::ADD:
                result = A + W;
                break;

            case CalcTypes::SUB:
                result = A - W;
                break;

            case CalcTypes::OR:
                result = A | W;
                break;

            case CalcTypes::AND:
                result = A & W;
                break;

            case CalcTypes::CARRY_ADD:
                result = A + W + cy.get();
                break;

            case CalcTypes::CARRY_SUB:
                result = A - W - cy.get();
                break;

            case CalcTypes::NOT:
                result = ~A;
                break;

            case CalcTypes::DIRECT_A:
                result = A;
                break;
        }

        if (fen.get()) {
            cy.set(result < -128 || result > 127);
            z.set(!result);
        }

        return std::make_tuple<uint8_t, uint8_t, uint8_t>(
                   (result << 1) | (cy.get() & cn.get()),
                   result,
                   (result >> 1) | ((cy.get() & cn.get()) << 7)
               );
    }

    template<typename ReaderType, typename WriterType>
    bool _Bus::has_writer() const
    {
        return writer != WriterType::NONE;
    }

    template<typename ReaderType, typename WriterType>
    bool _Bus::has_reader() const
    {
        return !reader.empty();
    }

    template<typename ReaderType, typename WriterType>
    WriterType _Bus::get_writer() const
    {
        return writer;
    }

    template<typename ReaderType, typename WriterType>
    const std::vector<ReaderType> &_Bus::get_reader() const
    {
        return reader;
    }

    template<typename ReaderType, typename WriterType>
    void _Bus::set_writer(WriterType val)
    {
        if (has_writer())
            throw std::logic_error("this bus already has a writer");

        writer = val;
    }

    template<typename ReaderType, typename WriterType>
    void _Bus::add_reader(ReaderType val)
    {
        reader.push_back(val);
    }

    template<typename ReaderType, typename WriterType>
    void _Bus::clear_writer()
    {
        writer = WriterType::NONE;
    }

    template<typename ReaderType, typename WriterType>
    void _Bus::clear_reader()
    {
        reader.clear();
    }

    template<typename ReaderType, typename WriterType>
    uint8_t _Bus::get_data() const
    {
        if (!has_writer())
            throw std::logic_error("this bus has no writer");

        return data;
    }

    template<typename ReaderType, typename WriterType>
    void _Bus::set_data(uint8_t val)
    {
        if (!has_writer())
            throw std::logic_error("this bus has no writer");

        data = val;
    }

    extern template _Bus<DBusReaderType, DBusWriterType>;
    extern template _Bus<ABusReaderType, ABusWriterType>;
    extern template _Bus<IBusReaderType, IBusWriterType>;

    uint8_t Memory::get_addr() const
    {
        return addr;
    }

    void Memory::set_addr(uint8_t val)
    {
        addr = val;
    }

    uint8_t Memory::get_data() const
    {
        return mem.at(addr);
    }

    uint8_t Memory::get_data(uint8_t actaddr) const
    {
        return mem.at(actaddr);
    }

    void Memory::set_data(uint8_t val)
    {
        mem.at(addr) = val;
    }

    void Memory::set_data(uint8_t actaddr, uint8_t val)
    {
        mem.at(actaddr) = val;
    }

    void Memory::clear()
    {
        mem.fill(0);
    }

    uint8_t MicroProgramMemory::get_addr() const
    {
        return addr;
    }

    void MicroProgramMemory::set_addr(uint8_t val)
    {
        addr = val;
    }

    const Signals &MicroProgramMemory::get_data() const
    {
        return mem.at(addr);
    }

    const Signals &MicroProgramMemory::get_data(uint8_t actaddr) const
    {
        return mem.at(actaddr);
    }

    void MicroProgramMemory::set_data(const Signals &val)
    {
        mem.at(addr) = val;
    }

    void MicroProgramMemory::set_data(uint8_t actaddr, const Signals &val)
    {
        mem.at(actaddr) = val;
    }

    void MicroProgramMemory::clear()
    {
        mem.fill(Signals());
    }


    COP2K::COP2K(std::function<void(COP2K &, COP2KCallbackType)> callback)
        : l(0)
        , d(0)
        , r(0)
        , r0(0)
        , r1(0)
        , r2(0)
        , r3(0)
        , manual_dbus(true)
        , sa(false)
        , sb(false)
        , ireq(false)
        , iack(false)
        , running_manually(true)
        , halt(true)
        , manual_dbus_input(0)
        , upc(0)
        , pc(0)
        , mar(0)
        , ia(0)
        , st(0)
        , in(0)
        , out(0)
        , ir(0)
        , a(0)
        , w(0)
        , emwr(true)
        , emrd(true)
        , pcoe(true)
        , emen(true)
        , iren(true)
        , eint(true)
        , elp(true)
        , maren(true)
        , maroe(true)
        , outen(true)
        , sten(true)
        , rrd(true)
        , rwr(true)
        , x2(true)
        , x1(true)
        , x0(true)
        , wen(true)
        , aen(true)
        , s2(true)
        , s1(true)
        , s0(true)
    {
        pos_flag(FEN);
        pos_flag(CN);
    }

    void COP2K::run_forever()
    {
        while (!halt.get())
            run_clock();
    }

    void COP2K::run_clock()
    {
        get_control_signal();
        set_bus_status();
        modify_bus_data();
    }

    void COP2K::run_instruction()
    {
        // NOTE: we assume user has loaded opcode
        unsigned char clock_count = opcode.get_from_byte(upc.get()).signal_count;

        while (clock_count--)
            run_clock();
    }

    void trigger_interrupt()
    {
        ireq.pos();
    }

    uint8_t get_em_data(uint8_t addr) const
    {
        return em.get_data_at(addr);
    }

    void set_em_data(uint8_t addr, uint8_t val)
    {
        em.set_data_at(addr, val);
    }

    void clear_em()
    {
        em.clear();
    }

    const std::bitset<24> &get_um_data(uint8_t addr) const
    {
        return um.get_data_at(addr);
    }

    void set_um_data(uint8_t addr, const std::bitset<24> &val)
    {
        um.set_data_at(addr, val);
        opcode.patch_um(addr, val);
    }

    void set_um_data(uint8_t addr, unsigned bit_pos, bool val)
    {
        um.set_data_at(addr, bit_pos, val);
        opcode.patch_um(addr, bit_pos, val);
    }

    void clear_um()
    {
        um.clear();
        opcode.clear();
    }

    const DBus &get_dbus() const
    {
        return dbus;
    }

    const ABus &get_abus() const
    {
        return abus;
    }

    const IBus &get_ibus() const
    {
        return ibus;
    }

    void load_instruction(FILE *in)
    {
        opcode.load_instr_txt(in);

        for (const Opcode::Instruction &i : opcode)
            for (unsigned char j = 0; j < 4; j++)
                um.set_data_at(i.byte | j, i.microprogram.at(j));
    }

    void update_alu()
    {
        // note: must be careful not to cause another callback to
        // call cthis function
        alu.set_calc_type(
            static_cast<ALU::CalcTypes>(s2.get() << 2 | s1.get() << 1 | s0.get())
        );
        uint8_t _l, _d, _r;
        std::tie(_l, _d, _r) = alu.calc(a.get(), w.get());
        l.set(_l);
        d.set(_d);
        r.set(_r);
    }

    void get_control_signal()
    {
        // get control signal if running automatically
        if (running_manually.get())
            return;

        const std::bitset<24> &microprogram = um.get_data();
        s0.set(microprogram.test(0));
        s1.set(microprogram.test(1));
        s2.set(microprogram.test(2));
        aen.set(microprogram.test(3));
        wen.set(microprogram.test(4));
        x0.set(microprogram.test(5));
        x1.set(microprogram.test(6));
        x2.set(microprogram.test(7));
        set_fen(microprogram.test(8));
        set_cn(microprogram.test(9));
        rwr.set(microprogram.test(10));
        rrd.set(microprogram.test(11));
        sten.set(microprogram.test(12));
        outen.set(microprogram.test(13));
        maroe.set(microprogram.test(14));
        maren.set(microprogram.test(15));
        elp.set(microprogram.test(16));
        eint.set(microprogram.test(17));
        iren.set(microprogram.test(18));
        emen.set(microprogram.test(19));
        pcoe.set(microprogram.test(20));
        emrd.set(microprogram.test(21));
        emwr.set(microprogram.test(22));
    }

    void set_bus_status()
    {
        dbus.clear_reader();
        dbus.clear_writer();
        ibus.clear_reader();
        ibus.clear_writer();
        abus.clear_reader();
        abus.clear_writer();

        // if somebody is interrupting reply to them
        if (ireq.get() && !iack.get()) {
            ibus.set_writer(IBusWriterType::INTERRUPT);
            emrd.pos();
            iack.pos();
        }

        if (!emrd.get())
            ibus.set_writer(IBusWriterType::EM);

        if (!pcoe.get())
            abus.set_writer(ABusWriterType::PC);

        if (!emen.get()) {
            if (!emwr.get())
                dbus.add_reader(DBusReaderType::EM);

            if (!emrd.get())
                dbus.set_writer(DBusWriterType::EM);
        }

        if (!iren.get()) {
            ibus.add_reader(IBusReaderType::IR);
            ibus.add_reader(IBusReaderType::UPC);
        }

        if (!eint.get()) {
            iack.neg();
            ireq.neg();
        }

        if (!elp.get())
            dbus.add_reader(DBusReaderType::PC);

        if (!maren.get())
            dbus.add_reader(DBusReaderType::MAR);

        if (!maroe.get())
            abus.set_writer(ABusWriterType::MAR);

        if (!outen.get())
            dbus.add_reader(DBusReaderType::OUT);

        if (!sten.get())
            dbus.add_reader(DBusReaderType::ST);

        if (!rrd.get())
            dbus.set_writer(DBusWriterType::REG);

        if (!rwr.get())
            dbus.add_reader(DBusReaderType::REG);

        if (!wen.get())
            dbus.add_reader(DBusReaderType::W);

        if (!aen.get())
            dbus.add_reader(DBusReaderType::A);

        switch (x2.get() << 2 | x1.get() << 1 | x0.get()) {
            case 0:
                dbus.set_writer(DBusWriterType::IN);
                break;

            case 1:
                dbus.set_writer(DBusWriterType::IA);
                break;

            case 2:
                dbus.set_writer(DBusWriterType::ST);
                break;

            case 3:
                dbus.set_writer(DBusWriterType::PC);
                break;

            case 4:
                dbus.set_writer(DBusWriterType::D);
                break;

            case 5:
                dbus.set_writer(DBusWriterType::R);
                break;

            case 6:
                dbus.set_writer(DBusWriterType::L);
                break;

            case 7:
                break;
        }

        // manual dbus will override previous writer
        if (manual_dbus.get()) {
            dbus.clear_writer();
            dbus.set_writer(DBusWriterType::MANUAL);
        }
    }

    void modify_bus_data()
    {
        switch (abus.get_writer()) {
            case ABusWriterType::NONE:
                break;

            case ABusWriterType::MAR:
                abus.set_data(mar.get());
                break;

            case ABusWriterType::PC:
                // it may be subsequently overwritten by !ELP
                abus.set_data(pc.get());
                pc.set(pc.get() + 1);
                break;
        }

        switch (dbus.get_writer()) {
            case DBusWriterType::NONE:
                break;

            case DBusWriterType::IN:
                dbus.set_data(in.get());
                break;

            case DBusWriterType::IA:
                dbus.set_data(ia.get());
                break;

            case DBusWriterType::ST:
                dbus.set_data(st.get());
                break;

            case DBusWriterType::PC:
                dbus.set_data(pc.get());
                break;

            case DBusWriterType::D:
                dbus.set_data(d.get());
                break;

            case DBusWriterType::L:
                dbus.set_data(l.get());
                break;

            case DBusWriterType::R:
                dbus.set_data(r.get());
                break;

            case DBusWriterType::REG:
                switch (sb.get() << 1 | sa.get()) {
                    case 0:
                        dbus.set_data(r0.get());
                        break;

                    case 1:
                        dbus.set_data(r1.get());
                        break;

                    case 2:
                        dbus.set_data(r2.get());
                        break;

                    case 3:
                        dbus.set_data(r3.get());
                        break;
                }

                break;

            case DBusWriterType::EM:
                dbus.set_data(em.get_data());
                break;

            case DBusWriterType::MANUAL:
                dbus.set_data(manual_dbus_input.get());
                break;
        }

        switch (ibus.get_writer()) {
            case IBusWriterType::NONE:
                break;

            case IBusWriterType::EM:
                ibus.set_data(em.get_data());
                break;

            case IBusWriterType::INTERRUPT:
                ibus.set_data(0xB8);
                break;
        }

        for (ABusReaderType i : abus.get_reader())
            switch (i) {
                case ABusReaderType::EM:
                    em.set_addr(abus.get_data());
                    break;
            }

        for (DBusReaderType i : dbus.get_reader())
            switch (i) {
                case DBusReaderType::MAR:
                    mar.set(dbus.get_data());
                    break;

                case DBusReaderType::OUT:
                    out.set(dbus.get_data());
                    break;

                case DBusReaderType::ST:
                    st.set(dbus.get_data());
                    break;

                case DBusReaderType::PC:
                    if (
                        (ir.get() & 0x8) >> 3 == 1 || // jump unconditionally
                        ((ir.get() & 0xC) >> 2 == 0 && alu.cy.get()) || // jump on carry
                        ((ir.get() & 0xC) >> 2 == 1 && alu.z.get()) // jump on zero
                    )
                        pc.set(dbus.get_data());

                    break;

                case DBusReaderType::A:
                    a.set(dbus.get_data());
                    break;

                case DBusReaderType::W:
                    w.set(dbus.get_data());
                    break;

                case DBusReaderType::REG:
                    switch (sb.get() << 1 | sa.get()) {
                        case 0:
                            r0.set(dbus.get_data());
                            break;

                        case 1:
                            r1.set(dbus.get_data());
                            break;

                        case 2:
                            r2.set(dbus.get_data());
                            break;

                        case 3:
                            r3.set(dbus.get_data());
                            break;
                    }

                    break;

                case DBusReaderType::EM:
                    em.set_data(dbus.get_data());
                    break;
            }

        bool upc_modify = false;

        for (IBusReaderType i : ibus.get_reader())
            switch (i) {
                case IBusReaderType::IR:
                    ir.set(ibus.get_data());
                    sa.set(ibus.get_data() & (1 << 0));
                    sb.set(ibus.get_data() & (1 << 1));
                    break;

                case IBusReaderType::UPC:
                    upc_modify = true;
                    upc.set(ibus.get_data() & ~0x3);
                    um.set_addr(upc.get());
                    break;
            }

        if (!upc_modify)
            upc.set(upc.get() + 1);
    }

}

#undef _GET_FLAG
#undef _SET_FLAG
#undef _POS_FLAG
#undef _NEG_FLAG
#undef _GET_REGISTER
#undef _SET_REGISTER
