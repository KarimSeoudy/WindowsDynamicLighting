```bash
avrdude -p atmega32u4 -c avr109 -P COM8 -b 57600 -U flash:w:DynamicLighting.hex:i
```