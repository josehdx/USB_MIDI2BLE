// Control_surface_USB2MIDI

#include <Arduino.h>

#include <ESP32_Host_MIDI.h>

#include <Control_Surface.h>

// Instantiate MIDI over BLE and MIDI over USB interfaces
BluetoothMIDI_Interface btmidi;
USBMIDI_Interface usbmidi;
// Pipes allow routing between MIDI interfaces
BidirectionalMIDI_Pipe bidirectional_pipes;

void setup() {

  btmidi.setName("USBtoBLE"); //bt device name  

  // Route the MIDI input from the USB interface to the BLE interface,
  // and the MIDI input from the BLE interface to the USB interface
  usbmidi | bidirectional_pipes | btmidi;
  // Initialize the MIDI interfaces
  MIDI_Interface::beginAll();
}

void loop() {
  // Continuously poll all interfaces and route the traffic between them
  MIDI_Interface::updateAll();
}