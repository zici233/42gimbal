#include "usart.h"

/**********************************************************
***	Emm_V5.0�����ջ���������
***	��д���ߣ�ZHANGDATOU
***	����֧�֣��Ŵ�ͷ�ջ��ŷ�
***	�Ա����̣�https://zhangdatou.taobao.com
***	CSDN���ͣ�http s://blog.csdn.net/zhangdatou666
***	qq����Ⱥ��262438510
**********************************************************/

__IO bool rxFrameFlag = false;
__IO uint8_t rxCmd[FIFO_SIZE] = {0};
__IO uint8_t rxCount = 0;

static USART_TypeDef* usart_GetPortByAddr(uint8_t addr)
{
	return (addr == 2) ? USART2 : USART1;
}

static void usart_SendByte_To_Port(USART_TypeDef *USARTx, uint16_t data)
{
	__IO uint16_t t0 = 0;
	USARTx->DR = (data & (uint16_t)0x01FF);
	while(!(USARTx->SR & USART_FLAG_TXE))
	{
		++t0; if(t0 > 8000) { return; }
	}
}

static void usart_RxHandler(USART_TypeDef *USARTx)
{
	__IO uint16_t i = 0;
	if(USART_GetITStatus(USARTx, USART_IT_RXNE) != RESET)
	{
		fifo_enQueue((uint8_t)USART_ReceiveData(USARTx));
		USART_ClearITPendingBit(USARTx, USART_IT_RXNE);
	}
	else if(USART_GetITStatus(USARTx, USART_IT_IDLE) != RESET)
	{
		USARTx->SR; USARTx->DR;
		rxCount = fifo_queueLength();
		for(i = 0; i < rxCount; i++) { rxCmd[i] = fifo_deQueue(); }
		rxFrameFlag = true;
	}
}

/**
	* @brief   USART1�жϺ���
	* @param   ��
	* @retval  ��
	*/
void USART1_IRQHandler(void)
{
	usart_RxHandler(USART1);
}

void USART2_IRQHandler(void)
{
	usart_RxHandler(USART2);
}

/**
	* @brief   USART���Ͷ���ֽ�
	* @param   ��
	* @retval  ��
	*/
void usart_SendCmd(__IO uint8_t *cmd, uint8_t len)
{
	__IO uint8_t i = 0;
	USART_TypeDef *USARTx;
	if(len == 0) { return; }
	USARTx = usart_GetPortByAddr(cmd[0]);
	for(i = 0; i < len; i++) { usart_SendByte_To_Port(USARTx, cmd[i]); }
}

/**
	* @brief   USART����һ���ֽ�
	* @param   ��
	* @retval  ��
	*/
void usart_SendByte(uint16_t data)
{
	usart_SendByte_To_Port(USART1, data);
}


