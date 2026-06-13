#ifndef __GPIO_BSP_H
#define __GPIO_BSP_H

#include "stm32f4xx_conf.h"
#include <stdint.h>

/*
 * @brief  使能 GPIO 端口时钟
 * @param  gpio_clk: 端口时钟选择
 *         例如 RCC_AHB1Periph_GPIOA / RCC_AHB1Periph_GPIOB
 * @retval 无
 */
void gpio_clock_enable(uint32_t gpio_clk);

/*
 * @brief  初始化为普通推挽输出
 * @param  GPIOx : GPIO 端口，例如 GPIOA / GPIOB
 * @param  pin   : 引脚掩码，例如 GPIO_Pin_8
 * @param  speed : 输出速度，例如 GPIO_Speed_50MHz
 * @retval 无
 */
void gpio_output_pp_init(GPIO_TypeDef *GPIOx, uint16_t pin, GPIOSpeed_TypeDef speed);

/*
 * @brief  初始化为普通开漏输出
 * @param  GPIOx : GPIO 端口
 * @param  pin   : 引脚掩码
 * @param  speed : 输出速度
 * @retval 无
 */
void gpio_output_od_init(GPIO_TypeDef *GPIOx, uint16_t pin, GPIOSpeed_TypeDef speed);

/*
 * @brief  初始化为输入模式
 * @param  GPIOx : GPIO 端口
 * @param  pin   : 引脚掩码
 * @param  pupd  : 上下拉配置
 *         可选 GPIO_PuPd_NOPULL / GPIO_PuPd_UP / GPIO_PuPd_DOWN
 * @retval 无
 */
void gpio_input_init(GPIO_TypeDef *GPIOx, uint16_t pin, GPIOPuPd_TypeDef pupd);

/*
 * @brief  初始化为模拟输入模式
 * @param  GPIOx : GPIO 端口
 * @param  pin   : 引脚掩码
 * @retval 无
 */
void gpio_analog_init(GPIO_TypeDef *GPIOx, uint16_t pin);

/*
 * @brief  初始化为复用功能模式
 * @param  GPIOx  : GPIO 端口
 * @param  pin    : 引脚掩码
 * @param  speed  : 输出速度
 * @param  otype  : 输出类型
 *         可选 GPIO_OType_PP / GPIO_OType_OD
 * @param  pupd   : 上下拉配置
 * @param  pinSrc : 引脚源，例如 GPIO_PinSource9
 * @param  af     : 复用功能编号，例如 GPIO_AF_USART1
 * @retval 无
 */
void gpio_af_init(GPIO_TypeDef *GPIOx,
                  uint16_t pin,
                  GPIOSpeed_TypeDef speed,
                  GPIOOType_TypeDef otype,
                  GPIOPuPd_TypeDef pupd,
                  uint8_t pinSrc,
                  uint8_t af);

/*
 * @brief  输出高电平
 * @param  GPIOx : GPIO 端口
 * @param  pin   : 引脚掩码
 * @retval 无
 */
void gpio_set(GPIO_TypeDef *GPIOx, uint16_t pin);

/*
 * @brief  输出低电平
 * @param  GPIOx : GPIO 端口
 * @param  pin   : 引脚掩码
 * @retval 无
 */
void gpio_reset(GPIO_TypeDef *GPIOx, uint16_t pin);

/*
 * @brief  按电平写 GPIO
 * @param  GPIOx : GPIO 端口
 * @param  pin   : 引脚掩码
 * @param  value : 0 输出低电平，非 0 输出高电平
 * @retval 无
 */
void gpio_write(GPIO_TypeDef *GPIOx, uint16_t pin, uint8_t value);

/*
 * @brief  翻转 GPIO 输出电平
 * @param  GPIOx : GPIO 端口
 * @param  pin   : 引脚掩码
 * @retval 无
 */
void gpio_toggle(GPIO_TypeDef *GPIOx, uint16_t pin);

/*
 * @brief  读取 GPIO 输入电平
 * @param  GPIOx : GPIO 端口
 * @param  pin   : 引脚掩码
 * @retval 0 表示低电平，1 表示高电平
 */
uint8_t gpio_read(GPIO_TypeDef *GPIOx, uint16_t pin);

#endif
