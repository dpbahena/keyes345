#include "i2c_device.h"
#include <cstdio>
#include <cstring>
#include <cerrno>

#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <linux/i2c-dev.h>


I2CDevice::I2CDevice(const std::string &dev_path, int addr7) :fd_(-1), addr_(addr7)
{
    fd_ = ::open(dev_path.c_str(), O_RDWR);
    if (fd_ < 0) {
        std::fprintf(stderr, "open(%s) failedd: %s\n", dev_path.c_str(), std::strerror(errno));
        return;
    }
    if(::ioctl(fd_, I2C_SLAVE, addr7) < 0) {
        std::fprintf(stderr, "ioctl(I2C_SLAVE, 0x%02X) failed: %s\n", addr7, std::strerror(errno));
        ::close(fd_);
        fd_ = -1;
        return;
    }
}

I2CDevice::~I2CDevice()
{
    if (fd_ >= 0 ) ::close(fd_);
}

I2CDevice::I2CDevice(I2CDevice &&other) noexcept : fd_(other.fd_), addr_(other.addr_)
{
    other.fd_ = -1;
    other.addr_ = 0;
}

I2CDevice &I2CDevice::operator=(I2CDevice &&other) noexcept
{
    if (this != &other) {
        if (fd_ >= 0) ::close(fd_);
        fd_ = other.fd_;
        addr_ = other.addr_;
        other.fd_ = -1;
        other.addr_ = 0;
    }
    // TODO: insert return statement here
    return *this;
}

bool I2CDevice::ok() const
{
    return fd_ >= 0;
}

int I2CDevice::addr() const
{
    return addr_;
}

bool I2CDevice::writeReg(uint8_t reg, uint8_t val) const
{
    uint8_t buf[2] = { reg, val };
    if (::write(fd_, buf, 2) != 2 ) {
        std::fprintf(stderr, "write reg 0x%02X failed: %s\n", reg, std::strerror(errno));
        return false;
    }

    return true;
}

bool I2CDevice::readReg(uint8_t reg, uint8_t *out, size_t n) const
{
    // Write register address, then read N bytes
    if (::write(fd_, &reg, 1) != 1) {
        std::fprintf(stderr, "write reg addr 0x%02X failed: %s\n", reg, std::strerror(errno));
        return false;
    }

    ssize_t r = ::read(fd_, out, n);
    if (r != (ssize_t)n) {
        std::fprintf(stderr, "read reg 0x%02X (%zu bytes) failed: %s\n", reg, n, std::strerror(errno));
        return false;
    }

    return true;
}
