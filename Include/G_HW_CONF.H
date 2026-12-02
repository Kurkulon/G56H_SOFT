#ifndef G_HW_CONF_H__09_04_2025__17_28
#define G_HW_CONF_H__09_04_2025__17_28

#pragma once

#include <types.h>
#include <core.h>

#define CLKIN_MHz	16
#define MCK_MHz		96
#define MCK			(MCK_MHz*1000000)
#define NS2CLK(x)	(((x)*MCK_MHz+500)/1000)
#define US2CLK(x)	((x)*MCK_MHz)
#define MS2CLK(x)	((x)*MCK_MHz*1000)

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

#define REAL_TIME_CLOCK_DISABLE
#define SYSTEM_TICK_TIMER_ENABLE

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

//#define FRAM_SPI_MAINVARS_ADR 0
//#define FRAM_SPI_SESSIONS_ADR 0x200

#define FRAM_I2C_MAINVARS_ADR 0
#define FRAM_I2C_SESSIONS_ADR 0x200

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

#ifdef CPU_SAM4SA

	// Test Pins
	//  6 - PB3		
	//  9 - PA17	
	// 14 - PA22
	// 21 - PA14
	// 26 - PA26
	// 28 - PA11
	// 30 - PA9
	// 31 - PA8		- main loop
	// 32 - PA7
	// 55 - ERASE
	// 57 - PB11	
	// 63 - PB14

	// ++++++++++++++	SERCOM	++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

	#define SPI_SERCOM_NUM		0
	#define I2C_SERCOM_NUM		1
	//#define I2C_SERCOM_NUM	2
	#define UART3_MAN_NUM		3
//	#define UART4_SERCOM_NUM	4
//	#define UART5_MEM_NUM		5
//	#define UART6_TRM_NUM		6

	// ++++++++++++++	DMA	++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

	//#define	NAND_DMA			DMA_CH0
	////#define	DSP_SPI_DMA_RX		DMA_CH1
	//#define	UART7_DMA			DMA_CH2
	//#define	UART4_DMA			DMA_CH3
	//#define	SPI_DMA_TX			DMA_CH4
	//#define	SPI_DMA_RX			DMA_CH5
	//#define	NAND_MEMCOPY_DMA	DMA_CH6
	//#define	I2C_DMA				DMA_CH7
	////#define	DSP_SPI_DMA_RX		DMA_CH8

	////#define	DSP_SPI_DMA_TX		DMA_CH30
	//#define	CRC_DMA				DMA_CH31

	// ++++++++++++++	EVENT	++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

	//#define EVENT_NAND_1	0
	////#define EVENT_NAND_2	1
	////#define EVENT_NAND_3	2
	//#define EVENT_MANR_1	3
	//#define EVENT_MANR_2	4

	// ++++++++++++++	TC	++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

	#define MANT_TC			0
	//#define CRCDMA_TC		TC1
	//#define 				TC2
	//#define 				TC3
	//#define 				TC4
	//#define 				TC5
	//#define 				TC6
	//#define 				TC7

	// ++++++++++++++	TCC	++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

	//#define MANT_TCC		TCC0
	////#define				TCC1
	//#define MANR_TCC		TCC2
	//#define SYNC_TCC		TCC3
	//#define NAND_TCC		TCC4
	////#define MltTmr		TCC4


	// ++++++++++++++	I2C	++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

	//#define PIO_I2C				HW::PIOA 
	//#define PIN_SDA				22 
	//#define PIN_SCL				23 
	//#define SDA					(1<<PIN_SDA) 
	//#define SCL					(1<<PIN_SCL) 
	//#define I2C_PMUX_SDA		PORT_PMUX_C 
	//#define I2C_PMUX_SCL		PORT_PMUX_C 
	//#define I2C_GEN_SRC			GEN_MCK
	//#define I2C_GEN_CLK			GEN_MCK_CLK
	#define I2C_BAUDRATE		400000 

	// ++++++++++++++	SPI	++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

	#define PIO_CS				HW::PIOA

	#define PIN_CS0				23 
	//#define PIN_CS1				11

	#define CS0					(1<<PIN_CS0) 
	//#define CS1				(1<<PIN_CS1) 

	#define CS_A				CS0

	#define SPI_BAUDRATE		8000000

	//#define Pin_SPI_IRQ_Set() HW::PIOB->BSET(15)		
	//#define Pin_SPI_IRQ_Clr() HW::PIOB->BCLR(15)		


	// ++++++++++++++	UART MAN	++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

	#define PIO_UTXD3			HW::PIOA
	#define PIO_URXD3			HW::PIOA 
	#define PIO_RTS3			HW::PIOB 
	//#define PMUX_UTXD3			0 
	//#define PMUX_URXD3			0 
	//#define PIN_UTXD3			6 
	//#define PIN_URXD3			5
	#define PIN_RTS3			4
	//#define UTXD3				(1<<PIN_UTXD3) 
	//#define URXD3				(1<<PIN_URXD3) 
	#define RTS3				(1<<PIN_RTS3) 
	//#define RCVUART				HW::USART0
	//#define PIO_RCVRTS			PIO_RTS3 
	//#define RCVRTS				RTS3
	//#define RTS2				RTS3 


	// ++++++++++++++	ADC		++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

	#define PIO_LOC				HW::PIOA
	#define PIN_LOC				20
	#define LOC					(1UL<<PIN_LOC) 

	// ++++++++++++++	GK		++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

	#define PIO_GK				HW::PIOA
	#define PIN_GK				28
	#define GK					(1UL<<PIN_GK) 

	#define PIO_GKEN			HW::PIOA
	#define PIN_GKEN			16
	#define GKEN				(1UL<<PIN_GKEN) 

	// ++++++++++++++	PIO INIT	++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

	#define PIOA_INIT_DIR		(PA0|PA1|PA2|PA07|PA08|PA15|PA16|PA17|PA19|PA21|PA22|CS_A|PA24|PA25|PA26|PA28|PA29|PA30)
	#define PIOA_INIT_SET		(CS_A)
	#define PIOA_INIT_CLR		(PA0|PA1|PA2|PA07|PA08|PA15|PA16|PA17|PA19|PA21|PA22|PA24|PA25|PA26|PA28|PA29|PA30)
	#define PIOA_TEST_MASK		(0)

	#define PIOB_INIT_DIR		(PB0|PB1|PB8|PB10|PB11|PB13|PB14)
	#define PIOB_INIT_SET		(0)
	#define PIOB_INIT_CLR		(PB0|PB1|PB8|PB10|PB11|PB13|PB14)
	#define PIOB_TEST_MASK		(0)

	#define PIOC_INIT_DIR		(0)
	#define PIOC_INIT_SET		(0)
	#define PIOC_INIT_CLR		(0)
	#define PIOC_TEST_MASK		(0)

	//#define TEST_PIN_DELAY		(MCK_MHz*10)

	#define Pin_MainLoop_Set()	HW::PIOA->BSET(8)
	#define Pin_MainLoop_Clr()	HW::PIOA->BCLR(8)
	#define Pin_MainLoop_Tgl()	HW::PIOA->BTGL(8)
	

#elif defined(WIN32) //++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

	#define BAUD2CLK(x)				(x)
	#define MT(v)					(v)
	#define Pin_MainLoop_Set()	
	#define Pin_MainLoop_Clr()	

#endif

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++




#endif // G_HW_CONF_H__09_04_2025__17_28
