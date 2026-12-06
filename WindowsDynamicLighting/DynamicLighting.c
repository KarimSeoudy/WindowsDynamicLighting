#include "DynamicLighting.h"
#include "light_ws2812.h"

#define LAMP_COUNT 60
#define LAMP_UPDATE_COMPLETE 0x01

/* Packed structures matching the HID Report Descriptor byte-for-byte */
typedef struct __attribute__((packed)) {
	uint16_t LampCount;
	uint32_t BoundingBoxWidthInMicrometers;
	uint32_t BoundingBoxHeightInMicrometers;
	uint32_t BoundingBoxDepthInMicrometers;
	uint32_t LampArrayKind;
	uint32_t MinUpdateIntervalInMicroseconds;
} LampArrayAttributesReport_t;

typedef struct __attribute__((packed)) {
	uint16_t LampId;
} LampAttributesRequestReport_t;

typedef struct __attribute__((packed)) {
	uint16_t LampId;
	uint32_t PositionXInMicrometers;
	uint32_t PositionYInMicrometers;
	uint32_t PositionZInMicrometers;
	uint32_t UpdateLatencyInMicroseconds;
	uint32_t LampPurposes;
	uint8_t  RedLevelCount;
	uint8_t  GreenLevelCount;
	uint8_t  BlueLevelCount;
	uint8_t  IntensityLevelCount;
	uint8_t  IsProgrammable;
	uint8_t  InputBinding;
} LampAttributesResponseReport_t;

typedef struct __attribute__((packed)) {
	uint8_t  LampCount;
	uint8_t  LampUpdateFlags;
	uint16_t LampIds[8];
	struct {
		uint8_t Red;
		uint8_t Green;
		uint8_t Blue;
		uint8_t Intensity;
	} Colors[8];
} LampMultiUpdateReport_t;

typedef struct __attribute__((packed)) {
	uint8_t  LampUpdateFlags;
	uint16_t LampIdStart;
	uint16_t LampIdEnd;
	uint8_t  Red;
	uint8_t  Green;
	uint8_t  Blue;
	uint8_t  Intensity;
} LampRangeUpdateReport_t;

typedef struct __attribute__((packed)) {
	uint8_t AutonomousMode;
} LampArrayControlReport_t;

/* Global LED state & tracking variables */
static struct cRGB led_buffer[LAMP_COUNT];
static uint16_t requested_lamp_id = 0;
static bool autonomous_mode = true;

/** Buffer to hold the previously generated HID report (Sized to max report: 64 bytes). */
static uint8_t PrevHIDReportBuffer[64];

USB_ClassInfo_HID_Device_t Generic_HID_Interface =
{
	.Config =
		{
			.InterfaceNumber              = INTERFACE_ID_GenericHID,
			.ReportINEndpoint             =
				{
					.Address              = GENERIC_IN_EPADDR,
					.Size                 = GENERIC_EPSIZE,
					.Banks                = 1,
				},
			.PrevReportINBuffer           = PrevHIDReportBuffer,
			.PrevReportINBufferSize       = sizeof(PrevHIDReportBuffer),
		},
};

/* Helper to apply intensity scaling and store RGB values for WS2812B */
static inline void SetLampColor(uint16_t id, uint8_t r, uint8_t g, uint8_t b, uint8_t intensity)
{
	if (id >= LAMP_COUNT) return;
	led_buffer[id].r = ((uint16_t)r * intensity) / 255;
	led_buffer[id].g = ((uint16_t)g * intensity) / 255;
	led_buffer[id].b = ((uint16_t)b * intensity) / 255;
}

/* Poll the Interrupt OUT endpoint (Endpoint 2) for high-speed Windows Dynamic Lighting Output reports */
static void Process_OUT_Endpoint(void)
{
	if (USB_DeviceState != DEVICE_STATE_Configured)
		return;

	Endpoint_SelectEndpoint(GENERIC_OUT_EPADDR);
	if (Endpoint_IsOUTReceived())
	{
		uint16_t PacketSize = Endpoint_BytesInEndpoint();
		if (PacketSize > 1 && PacketSize <= 64)
		{
			uint8_t OutBuffer[64];
			uint8_t ReportID = Endpoint_Read_8();
			uint16_t PayloadSize = PacketSize - 1;

			for (uint16_t i = 0; i < PayloadSize; i++)
			{
				OutBuffer[i] = Endpoint_Read_8();
			}

			Endpoint_ClearOUT();
			CALLBACK_HID_Device_ProcessHIDReport(&Generic_HID_Interface, ReportID, HID_REPORT_ITEM_Out, OutBuffer, PayloadSize);
		}
		else
		{
			Endpoint_ClearOUT();
		}
	}
}

int main(void)
{
	SetupHardware();

	/* Clear LED strip on boot */
	memset(led_buffer, 0, sizeof(led_buffer));
	ws2812_setleds(led_buffer, LAMP_COUNT);

	LEDs_SetAllLEDs(LEDMASK_USB_NOTREADY);
	GlobalInterruptEnable();

	for (;;)
	{
		Process_OUT_Endpoint();
		HID_Device_USBTask(&Generic_HID_Interface);
		USB_USBTask();
	}
}

void SetupHardware(void)
{
#if (ARCH == ARCH_AVR8)
	MCUSR &= ~(1 << WDRF);
	wdt_disable();
	clock_prescale_set(clock_div_1);
#endif

	LEDs_Init();
	USB_Init();
}

void EVENT_USB_Device_Connect(void)
{
	LEDs_SetAllLEDs(LEDMASK_USB_ENUMERATING);
}

void EVENT_USB_Device_Disconnect(void)
{
	LEDs_SetAllLEDs(LEDMASK_USB_NOTREADY);
}

void EVENT_USB_Device_ConfigurationChanged(void)
{
	bool ConfigSuccess = true;
	ConfigSuccess &= HID_Device_ConfigureEndpoints(&Generic_HID_Interface);
	ConfigSuccess &= Endpoint_ConfigureEndpoint(GENERIC_OUT_EPADDR, EP_TYPE_INTERRUPT, GENERIC_EPSIZE, 1);
	USB_Device_EnableSOFEvents();
	LEDs_SetAllLEDs(ConfigSuccess ? LEDMASK_USB_READY : LEDMASK_USB_ERROR);
}

void EVENT_USB_Device_ControlRequest(void)
{
	HID_Device_ProcessControlRequest(&Generic_HID_Interface);
}

void EVENT_USB_Device_StartOfFrame(void)
{
	HID_Device_MillisecondElapsed(&Generic_HID_Interface);
}

/** Handles GET_REPORT requests from Windows (Feature Reports 1 and 3) */
bool CALLBACK_HID_Device_CreateHIDReport(USB_ClassInfo_HID_Device_t* const HIDInterfaceInfo,
                                         uint8_t* const ReportID,
                                         const uint8_t ReportType,
                                         void* ReportData,
                                         uint16_t* const ReportSize)
{
	if (ReportType != HID_REPORT_ITEM_Feature)
	{
		*ReportSize = 0;
		return false;
	}

	if (*ReportID == 1) // LampArrayAttributesReport
	{
		LampArrayAttributesReport_t* report = (LampArrayAttributesReport_t*)ReportData;
		report->LampCount                       = LAMP_COUNT;
		report->BoundingBoxWidthInMicrometers   = 1000000; // 1 meter strip
		report->BoundingBoxHeightInMicrometers  = 10000;   // 10 mm
		report->BoundingBoxDepthInMicrometers   = 5000;    // 5 mm
		report->LampArrayKind                   = 3;       // 3 = LampArrayKindChassis
		report->MinUpdateIntervalInMicroseconds = 16000;   // ~60 FPS

		*ReportSize = sizeof(LampArrayAttributesReport_t);
		return true;
	}
	else if (*ReportID == 3) // LampAttributesResponseReport
	{
		LampAttributesResponseReport_t* report = (LampAttributesResponseReport_t*)ReportData;
		report->LampId                      = requested_lamp_id;
		report->PositionXInMicrometers      = (uint32_t)requested_lamp_id * 16666UL; // Spaced evenly across 1m
		report->PositionYInMicrometers      = 0;
		report->PositionZInMicrometers      = 0;
		report->UpdateLatencyInMicroseconds = 2000;
		report->LampPurposes                = 4;   // 4 = Accent lighting
		report->RedLevelCount               = 255;
		report->GreenLevelCount             = 255;
		report->BlueLevelCount              = 255;
		report->IntensityLevelCount         = 255;
		report->IsProgrammable              = 1;
		report->InputBinding                = 0;

		*ReportSize = sizeof(LampAttributesResponseReport_t);
		return true;
	}

	*ReportSize = 0;
	return false;
}

/** Handles SET_REPORT / OUT packets from Windows (Reports 2, 4, 5, and 6) */
void CALLBACK_HID_Device_ProcessHIDReport(USB_ClassInfo_HID_Device_t* const HIDInterfaceInfo,
                                          const uint8_t ReportID,
                                          const uint8_t ReportType,
                                          const void* ReportData,
                                          const uint16_t ReportSize)
{
	if (ReportID == 2 && ReportType == HID_REPORT_ITEM_Feature) // LampAttributesRequestReport
	{
		const LampAttributesRequestReport_t* req = (const LampAttributesRequestReport_t*)ReportData;
		if (req->LampId < LAMP_COUNT)
			requested_lamp_id = req->LampId;
	}
	else if (ReportID == 4) // LampMultiUpdateReport
	{
		const LampMultiUpdateReport_t* multi = (const LampMultiUpdateReport_t*)ReportData;
		uint8_t count = (multi->LampCount > 8) ? 8 : multi->LampCount;

		for (uint8_t i = 0; i < count; i++)
		{
			SetLampColor(multi->LampIds[i],
			             multi->Colors[i].Red,
			             multi->Colors[i].Green,
			             multi->Colors[i].Blue,
			             multi->Colors[i].Intensity);
		}

		if (multi->LampUpdateFlags & LAMP_UPDATE_COMPLETE)
		{
			ws2812_setleds(led_buffer, LAMP_COUNT);
		}
	}
	else if (ReportID == 5) // LampRangeUpdateReport
	{
		const LampRangeUpdateReport_t* range = (const LampRangeUpdateReport_t*)ReportData;
		uint16_t end = (range->LampIdEnd >= LAMP_COUNT) ? (LAMP_COUNT - 1) : range->LampIdEnd;

		for (uint16_t id = range->LampIdStart; id <= end; id++)
		{
			SetLampColor(id, range->Red, range->Green, range->Blue, range->Intensity);
		}

		if (range->LampUpdateFlags & LAMP_UPDATE_COMPLETE)
		{
			ws2812_setleds(led_buffer, LAMP_COUNT);
		}
	}
	else if (ReportID == 6 && ReportType == HID_REPORT_ITEM_Feature) // LampArrayControlReport
	{
		const LampArrayControlReport_t* ctrl = (const LampArrayControlReport_t*)ReportData;
		autonomous_mode = (ctrl->AutonomousMode != 0);

		/* Optional: Turn off LEDs when Windows enters Autonomous/Sleep mode */
		if (autonomous_mode)
		{
			memset(led_buffer, 0, sizeof(led_buffer));
			ws2812_setleds(led_buffer, LAMP_COUNT);
		}
	}
}
