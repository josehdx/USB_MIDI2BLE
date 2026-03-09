//ESP32_Host_MIDI

#include <Arduino.h>

#include <ESP32_Host_MIDI.h>

#include <Control_Surface.h>

void setup() {
  Serial.begin(115200);

  MIDIHandlerConfig cfg;
  cfg.bleName = "USB-BLE MIDI Bridge";  // name your phone/tablet will see
  midiHandler.begin(cfg);

  Serial.println("USB → BLE MIDI bridge ready");
}

void loop() {
  midiHandler.task();

  for (const auto& ev : midiHandler.getQueue()) {
    if (ev.status == "NoteOn") {
      midiHandler.sendNoteOn(ev.channel, ev.note, ev.velocity);
    } else if (ev.status == "NoteOff") {
      midiHandler.sendNoteOff(ev.channel, ev.note, ev.velocity);
    } else if (ev.status == "ControlChange") {
      midiHandler.sendControlChange(ev.channel, ev.note, ev.velocity);
    } else if (ev.status == "PitchBend") {
      midiHandler.sendPitchBend(ev.channel, ev.pitchBend);
    } else if (ev.status == "ProgramChange") {
      midiHandler.sendProgramChange(ev.channel, ev.note);
    }
  }

  midiHandler.clearQueue();
}