#pragma once
#include <cstdint>
#include <cstddef>
#include <string>

class I2CDevice {
    public:
        I2CDevice(const std::string& dev_path, int addr7);
        ~I2CDevice();

        // Non-copyable (fd ownership)
        I2CDevice(const I2CDevice&) = delete;
        I2CDevice& operator = (const I2CDevice&) = delete;

        // Movable
        I2CDevice(I2CDevice&& other) noexcept;
        I2CDevice& operator=(I2CDevice&& other) noexcept;

        bool ok() const;
        int addr() const;

        bool writeReg(uint8_t reg, uint8_t val) const;
        bool readReg(uint8_t reg, uint8_t* out, size_t n) const;
        
    private:
        int fd_;
        int addr_;

};