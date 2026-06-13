#include "gpio.h"

/*
 * @brief  使能 GPIO 端口时钟
 * @details F407 的 GPIO 挂在 AHB1 总线上，因此使用 RCC_AHB1PeriphClockCmd。
 */
void gpio_clock_enable(uint32_t gpio_clk)
{
    RCC_AHB1PeriphClockCmd(gpio_clk, ENABLE);
}

/*
 * @brief  初始化为普通推挽输出
 * @details 适用于 LED、控制脚、片选脚等普通数字输出场景。
 */
void gpio_output_pp_init(GPIO_TypeDef *GPIOx, uint16_t pin, GPIOSpeed_TypeDef speed)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    GPIO_InitStructure.GPIO_Pin = pin;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
    GPIO_InitStructure.GPIO_Speed = speed;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;

    GPIO_Init(GPIOx, &GPIO_InitStructure);
}

/*
 * @brief  初始化为普通开漏输出
 * @details 常用于软件 I2C、单总线等需要开漏输出的场景。
 */
void gpio_output_od_init(GPIO_TypeDef *GPIOx, uint16_t pin, GPIOSpeed_TypeDef speed)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    GPIO_InitStructure.GPIO_Pin = pin;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
    GPIO_InitStructure.GPIO_Speed = speed;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_OD;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;

    GPIO_Init(GPIOx, &GPIO_InitStructure);
}

/*
 * @brief  初始化为输入模式
 * @details 可根据实际硬件选择无上下拉、上拉或下拉。
 */
void gpio_input_init(GPIO_TypeDef *GPIOx, uint16_t pin, GPIOPuPd_TypeDef pupd)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    GPIO_InitStructure.GPIO_Pin = pin;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_PuPd = pupd;

    GPIO_Init(GPIOx, &GPIO_InitStructure);
}

/*
 * @brief  初始化为模拟输入模式
 * @details 常用于 ADC 输入脚，配置后可减少数字输入带来的干扰和功耗。
 */
void gpio_analog_init(GPIO_TypeDef *GPIOx, uint16_t pin)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    GPIO_InitStructure.GPIO_Pin = pin;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AN;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;

    GPIO_Init(GPIOx, &GPIO_InitStructure);
}

/*
 * @brief  初始化为复用功能模式
 * @details 用于 USART、SPI、I2C、TIM PWM 等外设引脚复用。
 *          调用本函数前，应先使能对应 GPIO 端口时钟和外设时钟。
 */
void gpio_af_init(GPIO_TypeDef *GPIOx,
                  uint16_t pin,
                  GPIOSpeed_TypeDef speed,
                  GPIOOType_TypeDef otype,
                  GPIOPuPd_TypeDef pupd,
                  uint8_t pinSrc,
                  uint8_t af)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    GPIO_InitStructure.GPIO_Pin = pin;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
    GPIO_InitStructure.GPIO_Speed = speed;
    GPIO_InitStructure.GPIO_OType = otype;
    GPIO_InitStructure.GPIO_PuPd = pupd;

    GPIO_Init(GPIOx, &GPIO_InitStructure);
    GPIO_PinAFConfig(GPIOx, pinSrc, af);
}

/*
 * @brief  输出高电平
 */
void gpio_set(GPIO_TypeDef *GPIOx, uint16_t pin)
{
    GPIO_SetBits(GPIOx, pin);
}

/*
 * @brief  输出低电平
 */
void gpio_reset(GPIO_TypeDef *GPIOx, uint16_t pin)
{
    GPIO_ResetBits(GPIOx, pin);
}

/*
 * @brief  按给定值写 GPIO 输出
 */
void gpio_write(GPIO_TypeDef *GPIOx, uint16_t pin, uint8_t value)
{
    if(value)
    {
        GPIO_SetBits(GPIOx, pin);
    }
    else
    {
        GPIO_ResetBits(GPIOx, pin);
    }
}

/*
 * @brief  翻转 GPIO 输出电平
 * @details 通过读取当前输出数据寄存器状态后再取反写回。
 */
void gpio_toggle(GPIO_TypeDef *GPIOx, uint16_t pin)
{
    if(GPIO_ReadOutputDataBit(GPIOx, pin) == Bit_SET)
    {
        GPIO_ResetBits(GPIOx, pin);
    }
    else
    {
        GPIO_SetBits(GPIOx, pin);
    }
}

/*
 * @brief  读取 GPIO 输入电平
 */
uint8_t gpio_read(GPIO_TypeDef *GPIOx, uint16_t pin)
{
    return (GPIO_ReadInputDataBit(GPIOx, pin) == Bit_SET) ? 1U : 0U;
}
