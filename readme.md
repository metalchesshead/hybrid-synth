**Web Application**
- Upload or draw wave shape, then press "send uart"
- Lookup table may also be downloaded as a txt file by pressing "export lut"
- Browser must support Web USB 

**User Input**
- Rotary encoders and potentiometers are used for control.
- When a knob is turned, it's function and value are shown on the display
- Pressing LFO knob toggles destination, which are currently VCF, VCO, and off

**Display**
- The SSD1306 display uses I2C communication
- Direct memory access of the I2C was implemented using Paul Stoffregen's DMA channel library. This allows the display to function independently of main loop. 

**MIDI**
- TRS is used for both MIDI input and audio output, the MIDI being the one closer to the display. The MIDI functions currently supported are note on/off and velocitiy. - Velocity is dictated by how hard the note is pressed, and in conjunction with the sustain knob, determines the volume of the note.

