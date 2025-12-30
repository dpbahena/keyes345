#include "keyes345.hpp"

int i2c_open(const char *dev, int addr7)
{
    int fd = open(dev, O_RDWR);
    if (fd < 0) {
        std::fprintf(stderr, "open(%s) failed: %s\n", dev, std::strerror(errno));
        return -1;
    }
    if (ioctl(fd, I2C_SLAVE, addr7) < 0) {
        std::fprintf(stderr, "ioctl(I2C_SLAVE, 0x%02X) failed: %s\n", addr7, std::strerror(errno));
        close(fd);
        return -1;
    }
    return fd;
}


bool i2c_write_reg(int fd, uint8_t reg, uint8_t val)
{
    
    uint8_t buf[2] = { reg, val };
    if (write(fd, buf, 2) != 2 ) {
        std::fprintf(stderr, "write reg 0x%02X failed: %s\n", reg, std::strerror(errno));
        return false;
    }

    return true;
}

bool i2c_read_reg(int fd, uint8_t reg, uint8_t *out, size_t n)
{
    // Write register address, then read N bytes
    if (write(fd, &reg, 1) != 1) {
        std::fprintf(stderr, "write reg addr 0x%02X failed: %s\n", reg, std::strerror(errno));
        return false;
    }

    ssize_t r = read(fd, out, n);
    if (r != (ssize_t)n) {
        std::fprintf(stderr, "read reg 0x%02X (%zu bytes) failed: %s\n", reg, n, std::strerror(errno));
        return false;
    }

    return true;
}

int16_t le16_to_i16(uint8_t lo, uint8_t hi)
{
    return (int16_t)((hi << 8) | lo);
}

int main(int argc, char** argv) {
    // Default to Jetson Nano I2C bus on J41 pins 3/5
    const char* dev = "/dev/i2c-1";

    // ADXL345 can be 0x53 or 0x1D depending on ALT ADDRESS pin state. 
    int addr = 0x53;
    if (argc >= 2) addr = std::strtol(argv[1], nullptr, 0);

    int fd = i2c_open(dev, addr);
    if (fd < 0) return 1;

    // Read DEVID to confirm it's really an ADXL345
    uint8_t devid = 0;
    if (!i2c_read_reg(fd, REG_DEVID, &devid, 1)) {
        close(fd);
        return 1;
    }
    std::printf("DEVID = 0x%02X\n", devid);
    if (devid != ADXL345_DEVID) {
        std::fprintf(stderr, "Unexpected DEVID. Check wiring/address (try 0x1D).\n");
        close(fd);
        return 2;
    }

    // Basic Config:
    // BW_RATE (0x2C): output data rate. 0x0A = 100 Hz (nice starting point)
    if (!i2c_write_reg(fd, REG_BW_RATE, 0x0A)) {close(fd); return 1; }

    // DATA_FORMAT (0X31):
    // bit3 FULL_RES=1, range bits=00 for +-2g. So 0x08
    if (!i2c_write_reg(fd, REG_DATA_FORMAT, 0x08)) {close(fd); return 1;}

    // POWER_CTL (0x2D):
    // set MEASURE bit (bit3) to start measurements => 0x08.
    if (!i2c_write_reg(fd, REG_POWER_CTL, 0x08)) {close(fd); return 1; }

    // Read loop
    while (true) {
        uint8_t raw[6] = {0};
        if (!i2c_read_reg(fd, REG_DATAX0, raw, sizeof(raw))) {
            break;
        }

        int16_t x = le16_to_i16(raw[0], raw[1]);
        int16_t y = le16_to_i16(raw[2], raw[3]);
        int16_t z = le16_to_i16(raw[4], raw[5]);

        // In FULL_RES mode, scale is ~3.9 mg/LSB (typical). for learning,
        // print raw counts first; later you can convert to g's.

        std::printf("raw x=%6d  y=%6d  z=%6d\n", x, y, z);
        usleep(100000);  // 100  ms

    }
    close(fd);
    return EXIT_SUCCESS;
}
