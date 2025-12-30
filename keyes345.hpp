#pragma once

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cerrno>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <linux/i2c-dev.h>

// ADXL345 registers
static constexpr uint8_t REG_DEVID          = 0x00;
static constexpr uint8_t REG_POWER_CTL      = 0x2D;
static constexpr uint8_t REG_DATA_FORMAT    = 0x31;
static constexpr uint8_t REG_BW_RATE        = 0x2C;
static constexpr uint8_t REG_DATAX0         = 0x32;

static constexpr uint8_t ADXL345_DEVID      = 0xE5;

static int i2c_open(const char* dev, int addr7);
static bool i2c_write_reg(int fd, uint8_t reg, uint8_t val);
static bool i2c_read_reg(int fd, uint8_t reg, uint8_t* out, size_t n);
static int16_t le16_to_i16(uint8_t lo, uint8_t hi);


