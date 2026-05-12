
#include "fnd_controller.h"
#include "spi.h"

temp_digit_t temp_fnd;

uint8_t _LED_0F[29];

typedef struct {
	GPIO_TypeDef* SCLK_port;
	uint16_t SCLK_pin;

	GPIO_TypeDef* RCLK_port;
	uint16_t RCLK_pin;

	GPIO_TypeDef* DIO_port;
	uint16_t DIO_pin;
}FND_HandleTypedef;

static SPI_HandleTypeDef * m_hspi;

static FND_HandleTypedef hfnd;

//void init_fnd(GPIO_TypeDef* SCLK_PORT, uint16_t SCLK_PIN,
//			  GPIO_TypeDef* RCLK_PORT, uint16_t RCLK_PIN,
//			  GPIO_TypeDef* DIO_PORT, uint16_t DIO_PIN)
void init_fnd(SPI_HandleTypeDef * hspi)
{
//	hfnd.SCLK_port = SCLK_PORT;
//	hfnd.SCLK_pin = SCLK_PIN;
//
//	hfnd.RCLK_port = RCLK_PORT;
//	hfnd.RCLK_pin = RCLK_PIN;
//
//	hfnd.DIO_port = DIO_PORT;
//	hfnd.DIO_pin = DIO_PIN;

	m_hspi = hspi;

  _LED_0F[0] = 0xC0; //0
  _LED_0F[1] = 0xF9; //1
  _LED_0F[2] = 0xA4; //2
  _LED_0F[3] = 0xB0; //3
  _LED_0F[4] = 0x99; //4
  _LED_0F[5] = 0x92; //5
  _LED_0F[6] = 0x82; //6
  _LED_0F[7] = 0xF8; //7
  _LED_0F[8] = 0x80; //8
  _LED_0F[9] = 0x90; //9
  _LED_0F[10] = 0x88; //A
  _LED_0F[11] = 0x83; //b
  _LED_0F[12] = 0xC6; //C
  _LED_0F[13] = 0xA1; //d
  _LED_0F[14] = 0x86; //E
  _LED_0F[15] = 0x8E; //F
  _LED_0F[16] = 0xC2; //G
  _LED_0F[17] = 0x89; //H
  _LED_0F[18] = 0xF9; //I
  _LED_0F[19] = 0xF1; //J
  _LED_0F[20] = 0xC3; //L
  _LED_0F[21] = 0xA9; //n
  _LED_0F[22] = 0xC0; //O
  _LED_0F[23] = 0x8C; //P
  _LED_0F[24] = 0x98; //q
  _LED_0F[25] = 0x92; //S
  _LED_0F[26] = 0xC1; //U
  _LED_0F[27] = 0x91; //Y
  _LED_0F[28] = 0xFE; //hight -
}

void send(uint8_t X) {

	HAL_SPI_Transmit(m_hspi, &X, 1, 100);

//	for (int i = 8; i >= 1; i--) {
//		if (X & 0x80) {
//			HAL_GPIO_WritePin(hfnd.DIO_port, hfnd.DIO_pin, 1);
//		}
//		else {
//			HAL_GPIO_WritePin(hfnd.DIO_port, hfnd.DIO_pin, 0);
//		}
//		X <<= 1;
//		HAL_GPIO_WritePin(hfnd.SCLK_port, hfnd.SCLK_pin, 0);
//		HAL_GPIO_WritePin(hfnd.SCLK_port, hfnd.SCLK_pin, 1);
//	}
}

void send_port(uint8_t X, uint8_t port){
	send(X);
	send(port);
	HAL_GPIO_WritePin(PB14_SPI2_RCK_GPIO_Port, PB14_SPI2_RCK_Pin, 0);
	HAL_GPIO_WritePin(PB14_SPI2_RCK_GPIO_Port, PB14_SPI2_RCK_Pin, 1);
}

void digit4_show(int n, int replay, int showZero)
{
	int n1, n2, n3, n4;
	n1 = n % 10;
	n2 = ((n % 100) / 10);
	n3 = ((n % 1000) / 100);
	n4 = n / 1000;

	for (int i = 0; i < replay; i++)
	{
		send_port(_LED_0F[n1], 0b0001);
		if (showZero || n>9)
		{
			send_port(_LED_0F[n2], 0b0010);
		}
		if (showZero || n>99)
		{
			send_port(_LED_0F[n3], 0b0100);
		}
		if (showZero || n>999)
		{
			send_port(_LED_0F[n4], 0b1000);
		}
	}
}


void temperature_show(int n, int replay)
{
	int n1, n2, n3, n4;
	n1 = n % 10;
	n2 = ((n % 100) / 10);
	n3 = ((n % 1000) / 100);
	n4 = n / 1000;

//	send_port(_LED_0F[n1], 0b0001);
//	send_port((_LED_0F[n2] & 0b01111111), 0b0010);
//
//	if (n>99)
//	{
//		send_port(_LED_0F[n3], 0b0100);
//	}
//	if (n>999)
//	{
//		send_port(_LED_0F[n4], 0b1000);
//	}

	for (int i = 0; i < replay; i++)
	{
		send_port(_LED_0F[n1], 0b0001);
		send_port((_LED_0F[n2] & 0b01111111), 0b0010);

		if (n>99)
		{
			send_port(_LED_0F[n3], 0b0100);
		}
		if (n>999)
		{
			send_port(_LED_0F[n4], 0b1000);
		}
	}
}

void showEachDigit(uint8_t n1, uint8_t n2, uint8_t n3, uint8_t n4, int digit)
{
	switch(digit) {
	case 1:
		send_port(_LED_0F[n1], 0b0001);
		break;
	case 2:
		send_port(_LED_0F[n2] & 0b01111111, 0b0010);
		break;
	case 3:
		send_port(_LED_0F[n3], 0b0100);
		break;
	case 4:
		send_port(_LED_0F[n4], 0b1000);
		break;
	default:
		break;
	}
}
