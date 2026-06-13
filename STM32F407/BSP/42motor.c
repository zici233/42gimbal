#include "42motor.h"
#include "Emm_V5.h"
#include "delay.h"
#include "usart.h"

static int motor42_target_pos = 0;

void motor42_pos_control(uint16_t speed, int clk)
{
	motor42_target_pos = clk;

	Emm_V5_Pos_Control(
		MOTOR42_ADDR,
		(motor42_target_pos >= 0 ? 0 : 1),
		speed,
		0,
		(uint32_t)ABS(motor42_target_pos),
		true,
		false
	);
}

void motor42_pos_reset(void)
{
	motor42_target_pos = 0;
	Emm_V5_Pos_Control(MOTOR42_ADDR, 0, 10, 0, 0, true, false);
}

void motor42_stop(void)
{
	Emm_V5_Stop_Now(MOTOR42_ADDR, false);
}

void motor42_pos_reset_to_zero(void)
{
	motor42_target_pos = 0;
	Emm_V5_Reset_CurPos_To_Zero(MOTOR42_ADDR);
}

int motor42_get_target_pos(void)
{
	return motor42_target_pos;
}

bool motor42_read_cur_pos_deg(uint8_t addr, float *pos_deg)
{
	uint32_t pos = 0;

	if(pos_deg == 0)
	{
		return false;
	}

	Emm_V5_Read_Sys_Params(addr, S_CPOS);

	while(rxFrameFlag == false);
	rxFrameFlag = false;

	if(rxCmd[0] == addr && rxCmd[1] == 0x36 && rxCount == 8)
	{
		pos = (uint32_t)(
			((uint32_t)rxCmd[3] << 24) |
			((uint32_t)rxCmd[4] << 16) |
			((uint32_t)rxCmd[5] << 8)  |
			((uint32_t)rxCmd[6] << 0)
		);

		*pos_deg = (float)pos * 360.0f / 65536.0f;

		if(rxCmd[2])
		{
			*pos_deg = -*pos_deg;
		}

		return true;
	}

	return false;
}

bool motor42_read_cur_pos_rad(uint8_t addr, float *pos_rad)
{
	float pos_deg = 0.0f;

	if(pos_rad == 0)
	{
		return false;
	}

	if(motor42_read_cur_pos_deg(addr, &pos_deg) == false)
	{
		return false;
	}

	*pos_rad = pos_deg * MOTOR42_PI / 180.0f;
	return true;
}

void motor42_searching(uint8_t addr1, uint8_t addr2, uint16_t rpm, uint16_t t_ms, uint16_t cycles)
{
	uint16_t i = 0;

	delay_ms(50);

	for(i = 0; i < cycles; i++)
	{
		if(t_ms > 0)
		{
			Emm_V5_Vel_Control(addr1, 0, rpm, 0, false);
			Emm_V5_Vel_Control(addr2, 0, rpm, 0, false);
			delay_ms(t_ms);

			Emm_V5_Vel_Control(addr1, 1, rpm, 0, false);
			Emm_V5_Vel_Control(addr2, 1, rpm, 0, false);
			delay_ms(t_ms * 2);

			Emm_V5_Vel_Control(addr1, 0, rpm, 0, false);
			Emm_V5_Vel_Control(addr2, 0, rpm, 0, false);
			delay_ms(t_ms);
		}
	}

	Emm_V5_Stop_Now(addr1, false);
	Emm_V5_Stop_Now(addr2, false);
}
