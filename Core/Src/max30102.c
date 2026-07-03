#include "max30102.h"

#define MAX30102_ADDRESS 0xAE // Alamat I2C MAX30102

I2C_HandleTypeDef *max30102_i2c;

// Fungsi bantuan untuk nulis ke dalam memori sensor
void max30102_write_reg(uint8_t reg, uint8_t data) {
    HAL_I2C_Mem_Write(max30102_i2c, MAX30102_ADDRESS, reg, 1, &data, 1, 100);
}

void max30102_init(I2C_HandleTypeDef *hi2c) {
    max30102_i2c = hi2c;

    // 1. Reset Sensor
    max30102_write_reg(0x09, 0x40);
    HAL_Delay(100);

    // 2. Setup Mode & Smoothing
    max30102_write_reg(0x08, 0x5F); // Rata-rata 4 sampel
    max30102_write_reg(0x09, 0x03); // Mode SpO2 (Nyalakan LED Merah & IR)
    max30102_write_reg(0x0A, 0x27); // Resolusi ADC & Kecepatan

    // 3. Kekuatan Lampu LED (Tingkat Kecerahan)
    max30102_write_reg(0x0C, 0x24); // LED Merah
    max30102_write_reg(0x0D, 0x24); // LED Inframerah

    // 4. Bersihkan memori agar siap baca
    max30102_write_reg(0x04, 0x00);
    max30102_write_reg(0x05, 0x00);
    max30102_write_reg(0x06, 0x00);
}

// Ambil data pantulan cahaya dari darah
void max30102_read_fifo(uint32_t *red, uint32_t *ir) {
    uint8_t buffer[6];
    HAL_I2C_Mem_Read(max30102_i2c, MAX30102_ADDRESS, 0x07, 1, buffer, 6, 100);

    // Gabungkan pecahan data menjadi angka utuh
    *red = ((buffer[0] << 16) | (buffer[1] << 8) | buffer[2]) & 0x03FFFF;
    *ir = ((buffer[3] << 16) | (buffer[4] << 8) | buffer[5]) & 0x03FFFF;
}
