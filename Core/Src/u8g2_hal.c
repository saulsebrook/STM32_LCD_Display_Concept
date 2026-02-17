#include "u8g2.h"
#include "main.h"

extern I2C_HandleTypeDef hi2c1;

static uint8_t i2c_buf[128];
static uint8_t i2c_buf_idx = 0;

uint8_t u8x8_byte_hw_i2c(u8x8_t *u8x8, uint8_t msg, uint8_t arg_int, void *arg_ptr)
{
    uint8_t *data;

    switch(msg)
    {
        case U8X8_MSG_BYTE_SEND:
            data = (uint8_t *)arg_ptr;
            while(arg_int > 0)
            {
                i2c_buf[i2c_buf_idx++] = *data;
                data++;
                arg_int--;
            }
            break;

        case U8X8_MSG_BYTE_START_TRANSFER:
            i2c_buf_idx = 0;
            break;

        case U8X8_MSG_BYTE_END_TRANSFER:
            HAL_I2C_Master_Transmit(&hi2c1, 0x78, i2c_buf, i2c_buf_idx, HAL_MAX_DELAY);
            break;

        default:
            return 0;
    }
    return 1;
}

uint8_t u8x8_gpio_and_delay(u8x8_t *u8x8, uint8_t msg, uint8_t arg_int, void *arg_ptr)
{
    switch(msg)
    {
        case U8X8_MSG_DELAY_MILLI:
            HAL_Delay(arg_int);
            break;

        default:
            return 0;
    }
    return 1;
}
