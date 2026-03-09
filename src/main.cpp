/**
 * Project: USB MIDI to BLE Bridge
 * Board: BPI Leaf S3
 * Target: Forward incoming MIDI from a USB Controller to Bluetooth LE
 */

#include <Arduino.h>
#include <ESP32_Host_MIDI.h> // Library for USB Host MIDI

// The MIDIHandler instance is usually provided by the ESP32_Host_MIDI library
// It manages both the USB Host hardware and the BLE MIDI server.

void setup() {
  // Use the high baud rate specified in the project configuration
  Serial.begin(921600); 

  // Configuration for the BLE MIDI device
  MIDIHandlerConfig cfg;
  cfg.bleName = "USB-BLE MIDI Bridge"; 
  
  // Initialize the handler. This sets up the USB Host stack and BLE
  midiHandler.begin(cfg);

  Serial.println("USB Host -> BLE MIDI Bridge Initialized");
  Serial.println("Connect a USB MIDI device to the ESP32-S3 OTG port.");
}

void loop() {
  // IMPORTANT: midiHandler.task() must be called frequently to process 
  // USB Host events and maintain the BLE connection
  midiHandler.task();

  // Check the queue for incoming messages from the USB Host
  for (const auto& ev : midiHandler.getQueue()) {
    
    // Process Note On
    if (ev.status == "NoteOn") {
      midiHandler.sendNoteOn(ev.channel, ev.note, ev.velocity);
    } 
    // Process Note Off
    else if (ev.status == "NoteOff") {
      midiHandler.sendNoteOff(ev.channel, ev.note, ev.velocity);
    } 
    // Process Control Change (Knobs/Sliders)
    else if (ev.status == "ControlChange") {
      midiHandler.sendControlChange(ev.channel, ev.note, ev.velocity);
    } 
    // Process Pitch Bend
    else if (ev.status == "PitchBend") {
      midiHandler.sendPitchBend(ev.channel, ev.pitchBend);
    } 
    // Process Program Change
    else if (ev.status == "ProgramChange") {
      midiHandler.sendProgramChange(ev.channel, ev.note);
    }
  }

  // Clear the queue after processing to prevent duplicate transmissions
  midiHandler.clearQueue();

  // yield() allows the ESP32 background tasks (like WiFi/BT) to run
  yield(); 
}