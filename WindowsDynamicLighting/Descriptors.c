#include "Descriptors.h"

/** HID class report descriptor for Windows Dynamic Lighting (LampArray - Usage Page 0x59). */
const USB_Descriptor_HIDReport_Datatype_t PROGMEM GenericReport[] =
{
	0x05, 0x59,                    // Usage Page (Lighting And Illumination)
	0x09, 0x01,                    // Usage (LampArray)
	0xA1, 0x01,                    // Collection (Application)

	// Report ID 1: LampArrayAttributesReport (Feature)
	0x85, 0x01,                    //   Report ID (1)
	0x09, 0x02,                    //   Usage (LampArrayAttributesReport)
	0xA1, 0x02,                    //   Collection (Logical)
	0x09, 0x03,                    //     Usage (LampCount)
	0x15, 0x00,                    //     Logical Minimum (0)
	0x27, 0xFF, 0xFF, 0x00, 0x00,  //     Logical Maximum (65535)
	0x75, 0x10,                    //     Report Size (16)
	0x95, 0x01,                    //     Report Count (1)
	0xB1, 0x03,                    //     Feature (Const, Var, Abs)
	0x09, 0x04,                    //     Usage (BoundingBoxWidthInMicrometers)
	0x09, 0x05,                    //     Usage (BoundingBoxHeightInMicrometers)
	0x09, 0x06,                    //     Usage (BoundingBoxDepthInMicrometers)
	0x09, 0x07,                    //     Usage (LampArrayKind)
	0x09, 0x08,                    //     Usage (MinUpdateIntervalInMicroseconds)
	0x15, 0x00,                    //     Logical Minimum (0)
	0x27, 0xFF, 0xFF, 0xFF, 0x7F,  //     Logical Maximum (2147483647)
	0x75, 0x20,                    //     Report Size (32)
	0x95, 0x05,                    //     Report Count (5)
	0xB1, 0x03,                    //     Feature (Const, Var, Abs)
	0xC0,                          //   End Collection

	// Report ID 2: LampAttributesRequestReport (Feature)
	0x85, 0x02,                    //   Report ID (2)
	0x09, 0x20,                    //   Usage (LampAttributesRequestReport)
	0xA1, 0x02,                    //   Collection (Logical)
	0x09, 0x21,                    //     Usage (LampId)
	0x15, 0x00,                    //     Logical Minimum (0)
	0x27, 0xFF, 0xFF, 0x00, 0x00,  //     Logical Maximum (65535)
	0x75, 0x10,                    //     Report Size (16)
	0x95, 0x01,                    //     Report Count (1)
	0xB1, 0x02,                    //     Feature (Data, Var, Abs)
	0xC0,                          //   End Collection

	// Report ID 3: LampAttributesResponseReport (Feature)
	0x85, 0x03,                    //   Report ID (3)
	0x09, 0x22,                    //   Usage (LampAttributesResponseReport)
	0xA1, 0x02,                    //   Collection (Logical)
	0x09, 0x21,                    //     Usage (LampId)
	0x15, 0x00,                    //     Logical Minimum (0)
	0x27, 0xFF, 0xFF, 0x00, 0x00,  //     Logical Maximum (65535)
	0x75, 0x10,                    //     Report Size (16)
	0x95, 0x01,                    //     Report Count (1)
	0xB1, 0x02,                    //     Feature (Data, Var, Abs)
	0x09, 0x23,                    //     Usage (PositionXInMicrometers)
	0x09, 0x24,                    //     Usage (PositionYInMicrometers)
	0x09, 0x25,                    //     Usage (PositionZInMicrometers)
	0x09, 0x27,                    //     Usage (UpdateLatencyInMicroseconds)
	0x09, 0x26,                    //     Usage (LampPurposes)
	0x15, 0x00,                    //     Logical Minimum (0)
	0x27, 0xFF, 0xFF, 0xFF, 0x7F,  //     Logical Maximum (2147483647)
	0x75, 0x20,                    //     Report Size (32)
	0x95, 0x05,                    //     Report Count (5)
	0xB1, 0x02,                    //     Feature (Data, Var, Abs)
	0x09, 0x28,                    //     Usage (RedLevelCount)
	0x09, 0x29,                    //     Usage (GreenLevelCount)
	0x09, 0x2A,                    //     Usage (BlueLevelCount)
	0x09, 0x2B,                    //     Usage (IntensityLevelCount)
	0x09, 0x2C,                    //     Usage (IsProgrammable)
	0x09, 0x2D,                    //     Usage (InputBinding)
	0x15, 0x00,                    //     Logical Minimum (0)
	0x26, 0xFF, 0x00,              //     Logical Maximum (255)
	0x75, 0x08,                    //     Report Size (8)
	0x95, 0x06,                    //     Report Count (6)
	0xB1, 0x02,                    //     Feature (Data, Var, Abs)
	0xC0,                          //   End Collection

	// Report ID 4: LampMultiUpdateReport (Output)
	0x85, 0x04,                    //   Report ID (4)
	0x09, 0x50,                    //   Usage (LampMultiUpdateReport)
	0xA1, 0x02,                    //   Collection (Logical)
	0x09, 0x03,                    //     Usage (LampCount)
	0x15, 0x00,                    //     Logical Minimum (0)
	0x25, 0x08,                    //     Logical Maximum (8)
	0x75, 0x08,                    //     Report Size (8)
	0x95, 0x01,                    //     Report Count (1)
	0x91, 0x02,                    //     Output (Data, Var, Abs)
	0x09, 0x55,                    //     Usage (LampUpdateFlags)
	0x15, 0x00,                    //     Logical Minimum (0)
	0x25, 0x01,                    //     Logical Maximum (1)
	0x75, 0x08,                    //     Report Size (8)
	0x95, 0x01,                    //     Report Count (1)
	0x91, 0x02,                    //     Output (Data, Var, Abs)
	0x09, 0x21,                    //     Usage (LampId)
	0x15, 0x00,                    //     Logical Minimum (0)
	0x27, 0xFF, 0xFF, 0x00, 0x00,  //     Logical Maximum (65535)
	0x75, 0x10,                    //     Report Size (16)
	0x95, 0x08,                    //     Report Count (8)
	0x91, 0x02,                    //     Output (Data, Var, Abs)
	0x09, 0x51,                    //     Usage (RedUpdateChannel)
	0x09, 0x52,                    //     Usage (GreenUpdateChannel)
	0x09, 0x53,                    //     Usage (BlueUpdateChannel)
	0x09, 0x54,                    //     Usage (IntensityUpdateChannel)
	0x09, 0x51,                    //     Usage (RedUpdateChannel)
	0x09, 0x52,                    //     Usage (GreenUpdateChannel)
	0x09, 0x53,                    //     Usage (BlueUpdateChannel)
	0x09, 0x54,                    //     Usage (IntensityUpdateChannel)
	0x09, 0x51,                    //     Usage (RedUpdateChannel)
	0x09, 0x52,                    //     Usage (GreenUpdateChannel)
	0x09, 0x53,                    //     Usage (BlueUpdateChannel)
	0x09, 0x54,                    //     Usage (IntensityUpdateChannel)
	0x09, 0x51,                    //     Usage (RedUpdateChannel)
	0x09, 0x52,                    //     Usage (GreenUpdateChannel)
	0x09, 0x53,                    //     Usage (BlueUpdateChannel)
	0x09, 0x54,                    //     Usage (IntensityUpdateChannel)
	0x09, 0x51,                    //     Usage (RedUpdateChannel)
	0x09, 0x52,                    //     Usage (GreenUpdateChannel)
	0x09, 0x53,                    //     Usage (BlueUpdateChannel)
	0x09, 0x54,                    //     Usage (IntensityUpdateChannel)
	0x09, 0x51,                    //     Usage (RedUpdateChannel)
	0x09, 0x52,                    //     Usage (GreenUpdateChannel)
	0x09, 0x53,                    //     Usage (BlueUpdateChannel)
	0x09, 0x54,                    //     Usage (IntensityUpdateChannel)
	0x09, 0x51,                    //     Usage (RedUpdateChannel)
	0x09, 0x52,                    //     Usage (GreenUpdateChannel)
	0x09, 0x53,                    //     Usage (BlueUpdateChannel)
	0x09, 0x54,                    //     Usage (IntensityUpdateChannel)
	0x09, 0x51,                    //     Usage (RedUpdateChannel)
	0x09, 0x52,                    //     Usage (GreenUpdateChannel)
	0x09, 0x53,                    //     Usage (BlueUpdateChannel)
	0x09, 0x54,                    //     Usage (IntensityUpdateChannel)
	0x15, 0x00,                    //     Logical Minimum (0)
	0x26, 0xFF, 0x00,              //     Logical Maximum (255)
	0x75, 0x08,                    //     Report Size (8)
	0x95, 0x20,                    //     Report Count (32)
	0x91, 0x02,                    //     Output (Data, Var, Abs)
	0xC0,                          //   End Collection

	// Report ID 5: LampRangeUpdateReport (Output)
	0x85, 0x05,                    //   Report ID (5)
	0x09, 0x60,                    //   Usage (LampRangeUpdateReport)
	0xA1, 0x02,                    //   Collection (Logical)
	0x09, 0x55,                    //     Usage (LampUpdateFlags)
	0x15, 0x00,                    //     Logical Minimum (0)
	0x25, 0x01,                    //     Logical Maximum (1)
	0x75, 0x08,                    //     Report Size (8)
	0x95, 0x01,                    //     Report Count (1)
	0x91, 0x02,                    //     Output (Data, Var, Abs)
	0x09, 0x61,                    //     Usage (LampIdStart)
	0x09, 0x62,                    //     Usage (LampIdEnd)
	0x15, 0x00,                    //     Logical Minimum (0)
	0x27, 0xFF, 0xFF, 0x00, 0x00,  //     Logical Maximum (65535)
	0x75, 0x10,                    //     Report Size (16)
	0x95, 0x02,                    //     Report Count (2)
	0x91, 0x02,                    //     Output (Data, Var, Abs)
	0x09, 0x51,                    //     Usage (RedUpdateChannel)
	0x09, 0x52,                    //     Usage (GreenUpdateChannel)
	0x09, 0x53,                    //     Usage (BlueUpdateChannel)
	0x09, 0x54,                    //     Usage (IntensityUpdateChannel)
	0x15, 0x00,                    //     Logical Minimum (0)
	0x26, 0xFF, 0x00,              //     Logical Maximum (255)
	0x75, 0x08,                    //     Report Size (8)
	0x95, 0x04,                    //     Report Count (4)
	0x91, 0x02,                    //     Output (Data, Var, Abs)
	0xC0,                          //   End Collection

	// Report ID 6: LampArrayControlReport (Feature)
	0x85, 0x06,                    //   Report ID (6)
	0x09, 0x70,                    //   Usage (LampArrayControlReport)
	0xA1, 0x02,                    //   Collection (Logical)
	0x09, 0x71,                    //     Usage (AutonomousMode)
	0x15, 0x00,                    //     Logical Minimum (0)
	0x25, 0x01,                    //     Logical Maximum (1)
	0x75, 0x08,                    //     Report Size (8)
	0x95, 0x01,                    //     Report Count (1)
	0xB1, 0x02,                    //     Feature (Data, Var, Abs)
	0xC0,                          //   End Collection

	0xC0                           // End Collection
};

const USB_Descriptor_Device_t PROGMEM DeviceDescriptor =
{
	.Header                 = {.Size = sizeof(USB_Descriptor_Device_t), .Type = DTYPE_Device},

	.USBSpecification       = VERSION_BCD(1,1,0),
	.Class                  = USB_CSCP_NoDeviceClass,
	.SubClass               = USB_CSCP_NoDeviceSubclass,
	.Protocol               = USB_CSCP_NoDeviceProtocol,

	.Endpoint0Size          = FIXED_CONTROL_ENDPOINT_SIZE,

	.VendorID               = 0x03EB,
	.ProductID              = 0x204F,
	.ReleaseNumber          = VERSION_BCD(1,0,5),

	.ManufacturerStrIndex   = STRING_ID_Manufacturer,
	.ProductStrIndex        = STRING_ID_Product,
	.SerialNumStrIndex      = STRING_ID_Serial,

	.NumberOfConfigurations = FIXED_NUM_CONFIGURATIONS
};

const USB_Descriptor_Configuration_t PROGMEM ConfigurationDescriptor =
{
	.Config =
		{
			.Header                 = {.Size = sizeof(USB_Descriptor_Configuration_Header_t), .Type = DTYPE_Configuration},

			.TotalConfigurationSize = sizeof(USB_Descriptor_Configuration_t),
			.TotalInterfaces        = 1,

			.ConfigurationNumber    = 1,
			.ConfigurationStrIndex  = NO_DESCRIPTOR,

			.ConfigAttributes       = (USB_CONFIG_ATTR_RESERVED | USB_CONFIG_ATTR_SELFPOWERED),

			.MaxPowerConsumption    = USB_CONFIG_POWER_MA(100)
		},

	.HID_Interface =
		{
			.Header                 = {.Size = sizeof(USB_Descriptor_Interface_t), .Type = DTYPE_Interface},

			.InterfaceNumber        = INTERFACE_ID_GenericHID,
			.AlternateSetting       = 0x00,

			.TotalEndpoints         = 2,

			.Class                  = HID_CSCP_HIDClass,
			.SubClass               = HID_CSCP_NonBootSubclass,
			.Protocol               = HID_CSCP_NonBootProtocol,

			.InterfaceStrIndex      = STRING_ID_Product
		},

	.HID_GenericHID =
		{
			.Header                 = {.Size = sizeof(USB_HID_Descriptor_HID_t), .Type = HID_DTYPE_HID},

			.HIDSpec                = VERSION_BCD(1,1,1),
			.CountryCode            = 0x00,
			.TotalReportDescriptors = 1,
			.HIDReportType          = HID_DTYPE_Report,
			.HIDReportLength        = sizeof(GenericReport)
		},

	.HID_ReportINEndpoint =
		{
			.Header                 = {.Size = sizeof(USB_Descriptor_Endpoint_t), .Type = DTYPE_Endpoint},

			.EndpointAddress        = GENERIC_IN_EPADDR,
			.Attributes             = (EP_TYPE_INTERRUPT | ENDPOINT_ATTR_NO_SYNC | ENDPOINT_USAGE_DATA),
			.EndpointSize           = GENERIC_EPSIZE,
			.PollingIntervalMS      = 0x05
		},

	.HID_ReportOUTEndpoint =
		{
			.Header                 = {.Size = sizeof(USB_Descriptor_Endpoint_t), .Type = DTYPE_Endpoint},

			.EndpointAddress        = GENERIC_OUT_EPADDR,
			.Attributes             = (EP_TYPE_INTERRUPT | ENDPOINT_ATTR_NO_SYNC | ENDPOINT_USAGE_DATA),
			.EndpointSize           = GENERIC_EPSIZE,
			.PollingIntervalMS      = 0x01
		},
};

const USB_Descriptor_String_t PROGMEM LanguageString = USB_STRING_DESCRIPTOR_ARRAY(LANGUAGE_ID_ENG);
const USB_Descriptor_String_t PROGMEM ManufacturerString = USB_STRING_DESCRIPTOR(L"Karim Seoudy");
const USB_Descriptor_String_t PROGMEM ProductString = USB_STRING_DESCRIPTOR(L"Karim's ATmega32U4 60-LED Dynamic Lighting");
const USB_Descriptor_String_t PROGMEM SerialString = USB_STRING_DESCRIPTOR(L"KDL-3587");

uint16_t CALLBACK_USB_GetDescriptor(const uint16_t wValue,
                                    const uint16_t wIndex,
                                    const void** const DescriptorAddress)
{
	const uint8_t  DescriptorType   = (wValue >> 8);
	const uint8_t  DescriptorNumber = (wValue & 0xFF);

	const void* Address = NULL;
	uint16_t    Size    = NO_DESCRIPTOR;

	switch (DescriptorType)
	{
		case DTYPE_Device:
			Address = &DeviceDescriptor;
			Size    = sizeof(USB_Descriptor_Device_t);
			break;
		case DTYPE_Configuration:
			Address = &ConfigurationDescriptor;
			Size    = sizeof(USB_Descriptor_Configuration_t);
			break;
		case DTYPE_String:
			switch (DescriptorNumber)
			{
				case STRING_ID_Language:
					Address = &LanguageString;
					Size    = pgm_read_byte(&LanguageString.Header.Size);
					break;
				case STRING_ID_Manufacturer:
					Address = &ManufacturerString;
					Size    = pgm_read_byte(&ManufacturerString.Header.Size);
					break;
				case STRING_ID_Product:
					Address = &ProductString;
					Size    = pgm_read_byte(&ProductString.Header.Size);
					break;
				case STRING_ID_Serial:
					Address = &SerialString;
					Size    = pgm_read_byte(&SerialString.Header.Size);
					break;
			}
			break;
		case HID_DTYPE_HID:
			Address = &ConfigurationDescriptor.HID_GenericHID;
			Size    = sizeof(USB_HID_Descriptor_HID_t);
			break;
		case HID_DTYPE_Report:
			Address = &GenericReport;
			Size    = sizeof(GenericReport);
			break;
	}

	*DescriptorAddress = Address;
	return Size;
}
