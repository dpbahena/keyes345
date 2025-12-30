#pragma once
#include <cstdint>
#include "i2c_device.h"

class ADXL345 {
    public:
        // Datasheet constant
        static constexpr uint8_t REG_DEVID          = 0x00;
        static constexpr uint8_t REG_POWER_CTL      = 0x2D;
        static constexpr uint8_t REG_DATA_FORMAT    = 0x31;
        static constexpr uint8_t REG_BW_RATE        = 0x2C;
        static constexpr uint8_t REG_DATAX0         = 0x32;

        static constexpr uint8_t ADXL345_DEVID      = 0xE5;

        struct RawXYZ {
            int16_t x{};
            int16_t y{};
            int16_t z{};
        };
        explicit ADXL345(I2CDevice& dev);

        bool probe(uint8_t& devid_out) const;
        bool isExpectedDevice() const;

        // Minimal init: 100 Hz, full-res +-2g measurement mode
        bool begin() const;
        bool readRaw(RawXYZ& out) const;
    
    private:
        I2CDevice& dev_;
        static int16_t le16_to_i16(uint8_t lo, uint8_t hi);
        
};