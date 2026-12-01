#include "hardware.h"
//#include "options.h"
//#include "hw_emac.h"
#include "CRC\CRC16.h"
#include "CRC\CRC16_CCIT.h"
#include "BOOT\boot_req.h"
#include "req.h"
#include "list.h"
#include "PointerCRC.h"
#include "SEGGER_RTT\SEGGER_RTT.h"
#include "hw_com.h"
#include "TaskList.h"
#include "FLASH\Nand_ECC.h"
#include "CRC\CRC_CCITT_DMA.h"

//#define RCV_TESTREQ02

#ifdef WIN32

#include <conio.h>
//#include <stdio.h>

//static const bool __WIN32__ = true;

#else

//static const bool __WIN32__ = false;

//#pragma diag_suppress 546,550,177

#endif

#if defined(WIN32) || defined(_DEBUG)
//#define __TEST__
#endif

enum { VERSION = 0x200 };

//#pragma O0
//#pragma Otime

#ifndef _DEBUG
	static const bool __debug = false;
#else
	static const bool __debug = true;
#endif

//#define SENS_NUM	3
//#define NS2DSP(v) (((v)+10)/20)
//#define US2DSP(v) ((((v)*1000)+10)/20)


//List<ListItem> ListItem::freeItemList;

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

//#ifdef CPU_SAME53
//
//	#define FPS_PIN_SET()	HW::PIOA->BSET(25)
//	#define FPS_PIN_CLR()	HW::PIOA->BCLR(25)
//
//#elif defined(CPU_XMC48)
//
//	#define FPS_PIN_SET()	HW::P2->BSET(13)
//	#define FPS_PIN_CLR()	HW::P2->BCLR(13)
//
//#elif defined(WIN32)
//
//	#define FPS_PIN_SET()	
//	#define FPS_PIN_CLR()	
//
//#endif

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

__packed struct MainVars // NonVolatileVars  
{
	u32 timeStamp;

	u16 numDevice;
	u16 gkEnable;

};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

static MainVars mv;

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++


static u32 fps;
//static i16 tempClock = 0;
//static i16 cpu_temp = 0;

static ManMsg manRcvData;

static u16 manTrmData[50];
static u16 manTrmBaud = 0;

static u16 manReqWord = 0x0100;
static u16 manReqMask = 0xFF00;

static u16 verDevice = VERSION;
static bool numDevValid = false;

//static i16 temperature = 0;
//static i16 cpuTemp = 0;
static i16 temp = 0;

static byte svCount = 0;

static i16 loc = 0;
static i16 locMin = 0;
static i16 locMax = 0;
static i32 locFlt = 0;
static i32 locAvg = 0;

static u32 gkPrevTime = 0;

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

static u16 framErrorMask = 0;

enum { FRAM_ERROR_LOADVARS = 0, FRAM_ERROR_ECC, FRAM_ERROR_PARECC, FRAM_CORR_ECC, FRAM_NOACKR, FRAM_NOACKW, FRAM_LOAD_OK };

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

void SaveMainParams()
{
	svCount = 1;
}

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

void SetNumDevice(u16 num)
{
	mv.numDevice = num;
}

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

u16 GetNumDevice()
{
	return mv.numDevice;
}

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

u16 GetVersionDevice()
{
	return verDevice;
}

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++


//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++


//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++


//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++


static u16 RequestMan_00(u16 *data, u16 len, ManMsg **msg)
{
	if (len == 0 || len > 1 || msg == 0 || *msg == 0) return 0;

	__packed u16 *out = (*msg)->data;
	__packed u16 *start = out;

	*(out++)	= data[0];			//	1. ответное слово
	*(out++)	= mv.numDevice;		//	2. номер прибора
	*(out++)	= verDevice;		//	3. версия прибора

	return out - start;
}

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

static u16 RequestMan_10(u16 *data, u16 len, ManMsg **msg)
{
	if (len == 0 || len > 1 || msg == 0 || *msg == 0) return 0;

	__packed u16 *out = (*msg)->data;
	__packed u16 *start = out;

	*(out++)	= data[0];			//	1. ответное слово
	*(out++)	= 0;				//	2. Наполнение сти (0-100%)
	*(out++)	= 0;				//	3. Вкл/выкл сти
	*(out++)	= mv.gkEnable;		//	4. Вкл/выкл гк

	return out - start;
}

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

static u16 RequestMan_20(u16 *data, u16 len, ManMsg **msg)
{
	if (len == 0 || len > 1 || msg == 0 || *msg == 0) return 0;

	DataPointer out((*msg)->data);
	__packed u16 *start = out.w;

	u32 t = GetCYCCNT();

	*(out.w++)	= data[0];						//	1. ответное слово
	*(out.d++)	= GetMilliseconds();			//	2,3. Время (мс uint32_t)
	*(out.w++)	= 0;							//	4.	Ацп [0] (uint16_t)
	*(out.w++)	= 0;							//	5.	Ацп [1] (uint16_t)
	*(out.w++)	= 0;							//	6.	Ацп [2] (uint16_t)
	*(out.w++)	= 0;							//	7.	Ацп [3] (uint16_t)
	*(out.w++)	= 0;							//	8.	Ацп [4] (uint16_t)
	*(out.w++)	= 0;							//	9.	Ацп [5] (uint16_t)
	*(out.w++)	= 0;							//	10.	Ацп [6] (uint16_t)
	*(out.w++)	= 0;							//	11.	Ацп [7] (uint16_t)
	*(out.d++)	= (t-gkPrevTime)/US2CLK(1);		//	12,13. Период накопления гк(микросекунд) (uint32_t)
	*(out.w++)	= 0;							//	14. Гк (имп/пер)(uint16_t)
	*(out.w++)	= locMax;						//	15. Лм макс (int16_t)
	*(out.w++)	= locMin;						//	16. Лм мин (int16_t)
	*(out.w++)	= loc;							//	17. Лм  (int16_t)
	*(out.w++)	= 0;							//	18. Влагомер (uint16_t ед. ацп)
	*(out.w++)	= 0;							//	19. ACC X (int16_t ед. ацп)
	*(out.w++)	= 0;							//	20. ACC Y (int16_t ед. ацп)
	*(out.w++)	= 0;							//	21. ACC Z (int16_t ед. ацп)
	*(out.w++)	= temp;							//	22. Температура в приборе (гр.ц *10 int16_t)

	locMin = 0x7FFF;
	locMax = 0x8000;

	gkPrevTime = t;

	return out.w - start;
}

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

static u16 RequestMan_80(u16 *data, u16 len, ManMsg **msg)
{
	if (len < 3 || len > 3 || msg == 0 || *msg == 0) return 0;

	switch (data[1])
	{
		case 1:		// 0x1 - номер прибора

			mv.numDevice = data[2];

			break;

		case 2:		// 0x2 - резерв

			manTrmBaud = data[2] - 1;	//SetTrmBoudRate(data[2]-1);

			break;
	};

	(*msg)->data[0] = data[0];

	return 1;
}

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

static u16 RequestMan_90(u16 *data, u16 len, ManMsg **msg)
{
	if (len < 3 || len > 3 || msg == 0 || *msg == 0) return 0;

	switch(data[1])
	{
		case 0x01:							break;	//	0x1 - Задать Наполнение шима sti (0-100%),
		case 0x02:							break;	//	0x2 - Вкл/выкл сти(0 - выкл, 1 - вкл), 
		case 0x03:	mv.gkEnable = data[2];	break;	//	0x3 - Вкл/выкл гк (0 - выкл, 1 - вкл)

		default:

			return false;
	};
 
	(*msg)->data[0] = data[0];

	return 1;
}

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

static u16 RequestMan_F0(u16 *data, u16 len, ManMsg **msg)
{
	if (len > 1 || msg == 0 || *msg == 0) return false;

	SaveMainParams();

	(*msg)->data[0] = data[0];

	return 1;
}

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

static u16 RequestMan(u16 *data, u16 len, ManMsg **msg)
{
	u16 r = 0;

	u16 t = data[0];

	if ((t & manReqMask) != manReqWord || len < 1 || msg == 0 || *msg == 0)
	{
		return 0;
	};

	t = (t>>4) & 0xF;

	switch (t)
	{
		case 0x0: 	r = RequestMan_00(data, len, msg); break;
		case 0x1: 	r = RequestMan_10(data, len, msg); break;
		case 0x2: 	r = RequestMan_20(data, len, msg); break;
		case 0x8: 	r = RequestMan_80(data, len, msg); break;
		case 0x9:	r = RequestMan_90(data, len, msg); break;
		case 0xF:	r = RequestMan_F0(data, len, msg); break;
	};

	return r;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++


//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

static void UpdateMan()
{
	static byte i = 0;
	static ComPort::WriteBuffer wb;
	static ComPort::ReadBuffer rb;
	//static byte buf[1024];

	switch(i)
	{
	case 0:

		//manReqWord = mv.manAdr;

		rb.data = &manRcvData;
		rb.maxLen = sizeof(manRcvData);
		comMan.Read(&rb, ~0, US2COM(100));
		i++;

		break;

	case 1:

		if (!comMan.Update())
		{
			ManMsg *out = (ManMsg*)manTrmData;

			if (rb.recieved && rb.len >= sizeof(manRcvData.hdr)
				&& GetCRC16(&manRcvData.hdr, sizeof(manRcvData.hdr)) == 0
				&& GetCRC16((void*)manRcvData.data, manRcvData.hdr.dataLen) == manRcvData.hdr.dataCRC)
			{
				u16 len = RequestMan((u16*)manRcvData.data, manRcvData.hdr.dataLen>>1, &out);

				if (len != 0)
				{
					out->hdr.ver		= out->hdr.VER;
					out->hdr.magic		= 0x55;
					out->hdr.dataLen	= len*2;
					out->hdr.dataCRC	= GetCRC16((void*)out->data, out->hdr.dataLen);
					out->hdr.crc		= GetCRC16(&out->hdr, sizeof(out->hdr)-2);

					wb.data = out;
					wb.len = sizeof(out->hdr) + out->hdr.dataLen;

					comMan.Write(&wb);

					i++;

					break;
				};
			};

			i = 0;
		};

		break;

	case 2:

		if (!comMan.Update())
		{
			i = 0;
		};

		break;
	};
}

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++


//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++


//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++


//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

static void UpdateTemp()
{
	static byte i = 0;

	static DSCI2C dsc, dsc2;

//	static byte reg = 0;
	static u16 rbuf = 0;
	static byte buf[10];

	static TM32 tm;

	switch (i)
	{
		case 0:

			if (tm.Check(100))
			{
				if (!__debug) { HW::WDT->Update(); };

				buf[0] = 0;

				dsc.adr = 0x49;
				dsc.wdata = buf;
				dsc.wlen = 1;
				dsc.rdata = &rbuf;
				dsc.rlen = 2;
				dsc.wdata2 = 0;
				dsc.wlen2 = 0;

				if (I2C_AddRequest(&dsc))
				{
					i++;
				};
			};

			break;

		case 1:

			if (dsc.ready)
			{
				if (dsc.ack && dsc.readedLen == dsc.rlen)
				{
					i32 t = (i16)ReverseWord(rbuf);

					temp = (t * 10 + 64) / 128;
				};

				i = 0;
			};

			break;
	};
}

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

static void UpdateI2C()
{
	I2C_Update();
}

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

static void UpdateSPI()
{
	SPI_Update();
}

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

static void Update_Loc()
{
	loc = locFlt/64;

	locFlt += Get_Loc() - loc;

	i16 t = locAvg/4096;

	locAvg += loc - t;

	loc -= t;

	if (loc < locMin)
	{
		locMin = loc;
	}
	else if (loc > locMax)
	{
		locMax = loc;
	};
}

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++


//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++


//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

static void InitMainVars()
{
	mv.numDevice	= 11111;
	mv.gkEnable		= 0;

	SEGGER_RTT_WriteString(0, RTT_CTRL_TEXT_BRIGHT_CYAN "Init Main Vars Vars ... OK\n");
}

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

static void LoadVars()
{
	SEGGER_RTT_WriteString(0, RTT_CTRL_TEXT_BRIGHT_CYAN "Load Vars ... ");

	static DSCI2C dsc;
	static u16 romAdr = 0;

	byte buf[sizeof(mv)*2+16];

	bool c2 = false;

	bool loadVarsOk = false;

	framErrorMask = 0;

	romAdr = ReverseWord(FRAM_I2C_MAINVARS_ADR);

	dsc.wdata = &romAdr;
	dsc.wlen = sizeof(romAdr);
	dsc.wdata2 = 0;
	dsc.wlen2 = 0;
	dsc.rdata = buf;
	dsc.rlen = sizeof(buf);
	dsc.adr = 0x50;

	if (I2C_AddRequest(&dsc))
	{
		while (!dsc.ready) { I2C_Update(); };
	};

	if (!dsc.ack) framErrorMask |= (1<<FRAM_NOACKR);

	PointerCRC p(buf);

	u32 err = 0, corrErr = 0, parErr = 0;

	for (byte i = 0; i < 2; i++)
	{
		Nand_ECC_Corr(p.b, sizeof(mv)+2, 256, p.b+sizeof(mv)+2, &err, &corrErr, &parErr);

		p.CRC.w = 0xFFFF;
		p.ReadArrayB(&mv, sizeof(mv));
		p.ReadW();
		p.b += 3;

		if (p.CRC.w == 0) { c2 = true; break; };
	};

	if (c2)			framErrorMask |= 1<<FRAM_LOAD_OK;
	if (!c2)		framErrorMask |= 1<<FRAM_ERROR_LOADVARS;
	if (err)		framErrorMask |= 1<<FRAM_ERROR_ECC;
	if (corrErr)	framErrorMask |= 1<<FRAM_CORR_ECC;
	if (parErr)		framErrorMask |= 1<<FRAM_ERROR_PARECC;

	SEGGER_RTT_WriteString(0, RTT_CTRL_TEXT_BRIGHT_WHITE "FRAM I2C - "); SEGGER_RTT_WriteString(0, (c2) ? (RTT_CTRL_TEXT_BRIGHT_GREEN "OK\n") : (RTT_CTRL_TEXT_BRIGHT_RED "ERROR\n"));

	loadVarsOk = c2;

	if (!loadVarsOk)
	{
		InitMainVars();

		svCount = 2;
	};

	numDevValid = true;
}

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

static void SaveVars()
{
	static DSCI2C dsc;
	static u16 romAdr = 0;
	static byte buf[sizeof(mv) * 2 + 16];

	static byte i = 0;
	static TM32 tm;

	PointerCRC p(buf);

	switch (i)
	{
	case 0:

		if (svCount > 0)
		{
			svCount--;
			i++;
		};

		break;

	case 1:

		mv.timeStamp = GetMilliseconds();

		for (byte j = 0; j < 2; j++)
		{
			byte* start = p.b;
			p.CRC.w = 0xFFFF;
			p.WriteArrayB(&mv, sizeof(mv));
			p.WriteW(p.CRC.w);

			Nand_ECC_Calc(start, p.b-start, 256, p.b); p.b += 3; 
	};

		romAdr = ReverseWord(FRAM_I2C_MAINVARS_ADR);

		dsc.wdata = &romAdr;
		dsc.wlen = sizeof(romAdr);
		dsc.wdata2 = buf;
		dsc.wlen2 = p.b-buf;
		dsc.rdata = 0;
		dsc.rlen = 0;
		dsc.adr = 0x50;

		tm.Reset();

		I2C_AddRequest(&dsc);

		i++;

		break;

	case 2:

		if (dsc.ready || tm.Check(100))
		{
			if (!dsc.ack) framErrorMask |= (1<<FRAM_NOACKW);

			i = 0;
		};

		break;
};
}

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

static TaskList taskList;

static void InitTaskList()
{
	static Task tsk[] =
	{
		Task(UpdateTemp,			MS2CTM(1)	),
		Task(UpdateMan,				US2CTM(100)	),
		Task(UpdateI2C,				US2CTM(10)	),
		Task(SaveVars,				MS2CTM(1)	),
		Task(Update_Loc,			MS2CTM(1)	)
	};

	for (u16 i = 0; i < ArraySize(tsk); i++) taskList.Add(tsk+i);
}

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++


//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++


//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

static void Update()
{
	taskList.Update(); //UpdateMisc();
}

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

int main()
{
	SEGGER_RTT_WriteString(0, RTT_CTRL_TEXT_WHITE "main() start ...\n");

	#ifdef __TEST__

		Test_Ptr_MB();
		Test_ListPtr();
		Test_ListRef();

		#ifdef WIN32
			Test_MT_ListPtr();
			Test_MT_ListRef();
		#endif

	#endif

	TM32 tm;

	InitHardware();

	//__breakpoint(0);

	//static u16 crc1, crc2, crc3;
	//crc1 = GetCRC16_CCIT_refl(0, 16384);
	//crc2 = CRC_CCITT_DMA(0, 16384);
	//CRC_CCITT_PIO(0, 16384, &crc3);

	LoadVars();

	comMan.Connect(ComPort::ASYNC, 2000000, 0, 2);

	//comRcv.Connect(ComPort::ASYNC, RCV_COM_BAUDRATE, RCV_COM_PARITY, RCV_COM_STOPBITS);

	//__breakpoint(0);

	
	InitTaskList();

	u32 fc = 0;

	while (1)
	{
		Pin_MainLoop_Set();

		Update();

		Pin_MainLoop_Clr();

		fc++;

		if (tm.Check(1000))
		{ 
			fps = fc; fc = 0; 
		};

	}; // while (1)
}
