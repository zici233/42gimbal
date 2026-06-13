#ifndef __MOTOR42_H
#define __MOTOR42_H

#include "stm32f4xx.h"
#include <stdbool.h>

#define MOTOR42_ADDR                   0x01
#define MOTOR42_PI                     3.14159265358979323846f
#define MOTOR42_SEARCH_DEFAULT_CYCLES  5U

void motor42_pos_control(uint16_t speed, int clk);
void motor42_pos_reset(void);
void motor42_stop(void);
void motor42_pos_reset_to_zero(void);
int motor42_get_target_pos(void);
bool motor42_read_cur_pos_deg(uint8_t addr, float *pos_deg);
bool motor42_read_cur_pos_rad(uint8_t addr, float *pos_rad);
void motor42_searching(uint8_t addr1, uint8_t addr2, uint16_t rpm, uint16_t t_ms, uint16_t cycles);

#endif
