# USB_MIDI2BLE — Project Snapshot (stack=Arduino / PlatformIO, mode=sliced)

## Project Overview & Stack Summary

- **Repository:** `USB_MIDI2BLE`
- **Detected Stack:** `Arduino / PlatformIO` (`arduino`)
- **Tracked/Text Files Scanned:** `6` files (5.5 KB excluding build/cache/binary/secrets)
- **Top File Types:** `(no ext)` (4), `.ini` (1), `.cpp` (1)

## Git Status, Recent Commits & Redacted Env
```

-- git log -n 8 --oneline --
fe96ce1 baudrate reducion BLE working with powered devices
a07fb40 increasing debug level
14a5fbd removing control surface library
de82316 initial commit
```

## Project File Tree (Filtered)
```
  .gitignore                                                         94 bytes
  platformio.ini                                                    699 bytes
  include/README                                                   1264 bytes
  lib/README                                                       1054 bytes
  src/main.cpp                                                     1986 bytes
  test/README                                                       518 bytes
```

## Source & Config Snapshot (2/2 files, mode=sliced)
### `platformio.ini` (699 bytes, 20 lines)
```ini
    1: ; PlatformIO Project Configuration File
    2: ;
    3: ;   Build options: build flags, source filter
    4: ;   Upload options: custom upload port, speed and extra flags
    5: ;   Library options: dependencies, extra library storages
    6: ;   Advanced options: extra scripting
    7: ;
    8: ; Please visit documentation for the other options and examples
    9: ; https://docs.platformio.org/page/projectconf.html
   10: 
   11: [env:bpi_leaf_s3]
   12: platform = https://github.com/pioarduino/platform-espressif32/releases/download/55.03.37/platform-espressif32.zip
   13: board = bpi_leaf_s3
   14: framework = arduino
   15: lib_deps = sauloverissimo/ESP32_Host_MIDI@^5.1.0
   16: monitor_speed = 115200
   17: build_flags = 
   18: 	-D ARDUINO_USB_MODE=1
   19: 	-D CORE_DEBUG_LEVEL=3
   20: 	-D ARDUINO_USB_CDC_ON_BOOT=1
```

### `src/main.cpp` (1986 bytes, 63 lines)
```cpp
    1: /**
    2:  * Project: USB MIDI to BLE Bridge
    3:  * Board: BPI Leaf S3
    4:  * Target: Forward incoming MIDI from a USB Controller to Bluetooth LE
    5:  */
    6: 
    7: #include <Arduino.h>
    8: #include <ESP32_Host_MIDI.h> // Library for USB Host MIDI
    9: 
   10: // The MIDIHandler instance is usually provided by the ESP32_Host_MIDI library
   11: // It manages both the USB Host hardware and the BLE MIDI server.
   12: 
   13: void setup() {
   14:   // Use the high baud rate specified in the project configuration
   15:   Serial.begin(115200); 
   16: 
   17:   // Configuration for the BLE MIDI device
   18:   MIDIHandlerConfig cfg;
   19:   cfg.bleName = "USB-BLE MIDI Bridge"; 
   20:   
   21:   // Initialize the handler. This sets up the USB Host stack and BLE
   22:   midiHandler.begin(cfg);
   23: 
   24:   Serial.println("USB Host -> BLE MIDI Bridge Initialized");
   25:   Serial.println("Connect a USB MIDI device to the ESP32-S3 OTG port.");
   26: }
   27: 
   28: void loop() {
   29:   // IMPORTANT: midiHandler.task() must be called frequently to process 
   30:   // USB Host events and maintain the BLE connection
   31:   midiHandler.task();
   32: 
   33:   // Check the queue for incoming messages from the USB Host
   34:   for (const auto& ev : midiHandler.getQueue()) {
   35:     
   36:     // Process Note On
   37:     if (ev.status == "NoteOn") {
   38:       midiHandler.sendNoteOn(ev.channel, ev.note, ev.velocity);
   39:     } 
   40:     // Process Note Off
   41:     else if (ev.status == "NoteOff") {
   42:       midiHandler.sendNoteOff(ev.channel, ev.note, ev.velocity);
   43:     } 
   44:     // Process Control Change (Knobs/Sliders)
   45:     else if (ev.status == "ControlChange") {
   46:       midiHandler.sendControlChange(ev.channel, ev.note, ev.velocity);
   47:     } 
   48:     // Process Pitch Bend
   49:     else if (ev.status == "PitchBend") {
   50:       midiHandler.sendPitchBend(ev.channel, ev.pitchBend);
   51:     } 
   52:     // Process Program Change
   53:     else if (ev.status == "ProgramChange") {
   54:       midiHandler.sendProgramChange(ev.channel, ev.note);
   55:     }
   56:   }
   57: 
   58:   // Clear the queue after processing to prevent duplicate transmissions
   59:   midiHandler.clearQueue();
   60: 
   61:   // yield() allows the ESP32 background tasks (like WiFi/BT) to run
   62:   yield(); 
   63: }
```

