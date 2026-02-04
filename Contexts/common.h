#include "initializable.h"

// Formats context initialization and keeping a common context
/* Used for all apps */
struct CommonContext : public Initializable
{
    Memory&      memory;
    RxEthernet&  rx_eth;
    TxEthernet&  tx_eth;
    Qspi&        qspi;
    I2c&         i2c;
    Can&         can;
    CanBus&      can_bus;
    BootService& boot;
    TftpService& tftp;

    static CommonContext& instance()
    {
        static CommonContext ctx{
            Memory::instance(),
            RxEthernet::instance(),
            TxEthernet::instance(),
            Qspi::instance(),
            I2c::instance(),
            Can::instance(),
            CanBus::instance(),
            BootService::instance(),
            TftpService::instance()
        };
        return ctx;
    }


    void init() override
    {
        memory.init();
        rx_eth.init();
        tx_eth.init();
        qspi.init();
        i2c.init();
        can.init();
        can_bus.init();
        boot.init();
        tftp.init();
    }

private:
    CommonContext(Memory& m, RxEthernet& rx, TxEthernet& tx,
                  Qspi& q, I2c& i, Can& c,
                  CanBus& cb,
                  BootService& b, TftpService& t)
        : memory(m), rx_eth(rx), tx_eth(tx),
          qspi(q), i2c(i), can(c),
          can_bus(cb), boot(b), tftp(t)
    {}
};