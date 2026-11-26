
/* Week 4 / Ex2 - MPU6050 over I2C1. */
#include <string.h>
#include "main.h"
#include "mpu6050.h"

extern I2C_HandleTypeDef hi2c1;

#define MPU6050_ADDR      (0x68U << 1) // dia chi tu i2c là 8 bit, 7 bit dia chi dich 1 va bit cuoi la read/ write nen phai dich
#define REG_PWR_MGMT_1    0x6BU
#define REG_ACCEL_XOUT_H  0x3BU

volatile uint32_t so_lan_loi_i2c = 0;

static uint8_t cam_bien_san_sang = 0;

static int16_t be16(const uint8_t *p)
{
    return (int16_t)(
        ((uint16_t)p[0] << 8) | p[1] // ghep 2 byte 8 bit thanh mau 16 bit 
    );
}

void mpu6050_init(void)
{
    uint8_t wake = 0;

    /* Bat bo dem chu ky DWT */
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;

    DWT->CYCCNT = 0;

    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;

    /* Danh thuc MPU6050 */
    cam_bien_san_sang = (
        HAL_I2C_Mem_Write(
            &hi2c1,
            MPU6050_ADDR, // dia chi MPU
            REG_PWR_MGMT_1, // dia chi thanh ghi quan li nguon cua MPU
            I2C_MEMADD_SIZE_8BIT, // thanh ghi 8 bit
            &wake, // lay du lieu tu dia chi cua wake
            1U, // lay 1 byte
            100U // thoi gian doi truyen toi da
        ) == HAL_OK
    );

    if (!cam_bien_san_sang) {
        so_lan_loi_i2c++;
    }
}

void mpu6050_read_sample(sensor_sample_t *out)
{
    uint8_t buf[14];

    if (out == NULL) {
        return;
    }

    memset(out, 0, sizeof(*out)); //Xóa toàn bộ vùng nhớ của cấu trúc đầu ra out về 0

    out->timestamp = DWT->CYCCNT;

    if (!cam_bien_san_sang ||
        HAL_I2C_Mem_Read(
            &hi2c1,
            MPU6050_ADDR,
            REG_ACCEL_XOUT_H, // thanh ghi bat dau doc 0x3B
            I2C_MEMADD_SIZE_8BIT,
            buf, // mang dich chua 14 byte
            sizeof(buf),
            2U // timeout 2 tick bang 2ms
        ) != HAL_OK) {

        so_lan_loi_i2c++;
        return;
    }

    /* Gia toc 3 truc : 6 bytes */
    out->accel_x = be16(&buf[0]);
    out->accel_y = be16(&buf[2]);
    out->accel_z = be16(&buf[4]); 

    /* buf[6], buf[7] la nhiet do *: 2 bytes/

    /* Con quay hoi chuyen 3 truc: 6 bytes */
    out->gyro_x = be16(&buf[8]);
    out->gyro_y = be16(&buf[10]);
    out->gyro_z = be16(&buf[12]);
}
