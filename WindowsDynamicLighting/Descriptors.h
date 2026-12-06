/*
             LUFA Library
     Copyright (C) Dean Camera, 2021.

  dean [at] fourwalledcubicle [dot] com
           www.lufa-lib.org
*/

#ifndef _DESCRIPTORS_H_
#define _DESCRIPTORS_H_

	/* Includes: */
		#include <avr/pgmspace.h>

		#include <LUFA/Drivers/USB/USB.h>

		#include "Config/AppConfig.h"

	/* Type Defines: */
		typedef struct
		{
			USB_Descriptor_Configuration_Header_t Config;

			// Generic HID Interface
			USB_Descriptor_Interface_t            HID_Interface;
			USB_HID_Descriptor_HID_t              HID_GenericHID;
			USB_Descriptor_Endpoint_t             HID_ReportINEndpoint;
			USB_Descriptor_Endpoint_t             HID_ReportOUTEndpoint;
		} USB_Descriptor_Configuration_t;

		enum InterfaceDescriptors_t
		{
			INTERFACE_ID_GenericHID = 0,
		};

		enum StringDescriptors_t
		{
			STRING_ID_Language     = 0,
			STRING_ID_Manufacturer = 1,
			STRING_ID_Product      = 2,
			STRING_ID_Serial       = 3, /**< Serial Number string ID */
		};

	/* Macros: */
		/** Endpoint address of the Generic HID reporting IN endpoint. */
		#define GENERIC_IN_EPADDR         (ENDPOINT_DIR_IN  | 1)

		/** Endpoint address of the Generic HID reporting OUT endpoint. */
		#define GENERIC_OUT_EPADDR        (ENDPOINT_DIR_OUT | 2)

		/** Size in bytes of the Generic HID reporting endpoints. */
		#define GENERIC_EPSIZE            64

	/* Function Prototypes: */
		uint16_t CALLBACK_USB_GetDescriptor(const uint16_t wValue,
		                                    const uint16_t wIndex,
		                                    const void** const DescriptorAddress)
		                                    ATTR_WARN_UNUSED_RESULT ATTR_NON_NULL_PTR_ARG(3);

#endif
