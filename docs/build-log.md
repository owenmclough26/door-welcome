11/29/2026-Faced trouble flahing code to ESP-32 as with ClearCommError failed (PermissionError(13, 'Access is denied.', None, 5)) being displayed
Fix: Held down boot during upload to change the ESP-32 to flash mode
11/29/2026-Button wasn't working and OLED display was flickering
Cause: No pulldown resistor led to pin floating so it read random noise
Fix: Added INPUT_PULLUP and that fixed it using the ESP-32's internal resistor to hold pin high. Led to button having a defined state
