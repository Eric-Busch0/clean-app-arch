#pragma once    
#include "common.h"
#include "initializable.h"

struct PalContext : Initializable {
    Spi& spi1;
    Spi& spi2;

    if constexpr (LANE == 3)
    {
        Spi& spi3;
    }

    void init()
    {
        spi1.init();
        spi2.init();
#if LANE == 3
        spi3.init();
#endif
    }
};

struct DriverContext : Initializable
{
    Mil1553& mil_1553_bus;

    SpiAdc& spi_adc1;
    SpiAdc& spi_adc2;
    if constexpr (LANE == 3)
    {
        SpiAdc& spi_adc3;
    }

    PressureSensor& pressure_sensor;
    ServoMotor& servo_motor;

    void init() override
    {
        mil_1553_bus.init();
        spi_adc1.init();
        spi_adc2.init();
#if LANE == 3
        spi_adc3.init();
#endif
        pressure_sensor.init();
        servo_motor.init();
    }
};

struct ServiceContext : Initializable
{
    MyNewService&   service;

    void init() override
    {
        service.init();
    }
};

struct LruContext : Initializable
{
    Mdec& mdec;

    void init() override
    {
        mdec.init();
    }
};

struct SubsystemContext : Initializable
{
    RCS& rcs;

    void init() override
    {
        rcs.init();
    }
};

struct SystemAssembly : Initializable
{
    CommonContext   common;
    PalContext      pal;
    DriverContext   drivers;
    ServiceContext  services;
    SubsystemContext subsystems;

    static SystemAssembly& instance()
    {
        static SystemAssembly sys{
            // Common
            CommonContext{
                Memory::instance(),
                RxEthernet::instance(),
                TxEthernet::instance(),
                Qspi::instance(),
                I2c::instance(),
                Can::instance(),
                CanBus::instance(),
                BootService::instance(),
                TftpService::instance()
            },

            // PAL
            PalContext{
                Spi<1>::instance(),
                Spi<2>::instance(),
#if LANE == 3
                Spi<3>::instance(),
#endif
            },

            // Drivers
            DriverContext{
                Mil1553::instance(),
                SpiAdc::instance(1),
                SpiAdc::instance(2),
#if LANE == 3
                SpiAdc::instance(3),
#endif
                PressureSensor::instance(),
                ServoMotor::instance()
            },

            // Services
            ServiceContext{
                MyNewService::instance()
            },

            SubsystemContext {
               .rcs =  {drivers.pressure_sensor, drivers.servo_motor}
            }
        };

        return sys;
    }
    void init()
    {
        common.init();
        pal.init();
        drivers.init();
        services.init();
        subsystems.init();
    }
private:
    SystemAssembly(CommonContext ctx,
                   PalContext ptx,
                   DriverContext dtx,
                   ServiceContext stx,
                   SubsystemContext ssx)
        : common(ctx)
        , pal(ptx)
        , drivers(dtx)
        , services(stx)
        , subsystems(ssx)
    {}
};