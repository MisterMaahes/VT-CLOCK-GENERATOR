# VT Clock Generator

**Version 1.0**

A Windows utility for generating traditional television videotape (VT) countdown clocks.

The generator recreates the familiar monochrome clock face, programme information, IDENT markings, countdown hand and audible cue, and exports the result as an MP4 video suitable for appending to the beginning of a video recording.


### Pre-set mode:

Enter the production details in the main window:

Programme Title: Name of program (e.g "Star Trek")
Episode Title: Name of episode (e.g "Plato's Stepchildren")
Duration: Length of program, in minutes and seconds.
Part: Specifies if this is a multiple part recording, use "1 of 1", if not.
Transmission date: Date the program is to be transmitted.
Tape no: ID number for the tape.
Studio: Producition studio which created the tape.
Countdown from: Specifies where the clock starts.


Select **Generate Clock** to preview the countdown and export the MP4. The output filename is generated from the programme metadata.


### Free Text mode

Select **Free Text Mode** to replace the structured programme fields with a multiline text box.


## Output specification

| Parameter | Value |
| --- | --- |
| Resolution | 640 × 480 |
| Aspect ratio | 4:3 |
| Frame rate | 25 fps |
| Container | MP4 |
| Video codec | H.264 |
| Audio codec | AAC |
| Audible cue | 1 kHz tone, 40 ms, at 10 seconds remaining |
| End of countdown | Black screen for the final two seconds |

For a 30-second countdown, the cue occurs 20 seconds into the exported video, followed by a cut to black at 28 seconds.

The video is encoded using FFmpeg and saved in the application's working directory. Existing files with the same name may be overwritten; choose filenames accordingly.


FAQ:

######################################################################################################################################################
Q: What does the "VT" in "VT clock" stand for?

A: "Video Tape"

######################################################################################################################################################
Q: Where are VT clocks used?

A: In British TV, by regulations. Some other countries have used them, but I believe it's only in GB that they're required. 

######################################################################################################################################################
Q: Why are VT clocks used?

A: It's difficult to know, the actual history is poorly documented, from what's available this seems to be the idea:

Quadruplex tape (used in early TV broadcasts) takes about 8 seconds to spin up to playback speed, this meant the tape needed to be started BEFORE 
the program went out, thus: some filler material was needed. Footage of a countdown clock was useful filler because it gave the engineer some
indication of when the filler ended and the program began. Eventually footage of a physical clock gave way to footage of an electronic clock.

######################################################################################################################################################
Q: Are VT clocks obsolete?

A: As far as I can tell, yes. Modern broadcast equipment is automated and uses the more sophisticated SMPTE timecode system to trigger broadcast, there
doesn't seem to be any practical justification for having a graphic of a ticking clock on screen and this has been the case since the 80's at least.

######################################################################################################################################################
Q: What is the "IDENT" area on the clockface for?

A: It indicates that this is the ideal area for an audio recording which identifies the tapes contents, i.e "'On the Busses', 'Goodbye Blakey'
Season 3, episode 12, TX date: 11-12-1972" from the authentic samples of VT clocks I've managed to find, almost nobody actually used this after
physical VT clocks were replaced by electronic ones.

######################################################################################################################################################
Q: Do the Pre-defined fields correspond to any real-life broadcast regulation?

A: No. All examples of VT Clocks I've found differ wildly in terms of what info they display, I don't think there was any established standard and
from what I can tell, real VT Clock generators all operated in "Free Text Mode" and came equipped with a PC-style keyboard.

######################################################################################################################################################
Q: Does the design of the VT clock have any historical significance?

A: Possibly. Before electronic VT Clocks were developed the mechanical clocks varied significantly in design from alarm clocks embedded in chalkboards
to more sophisticated and intergrated designs. I've heard that the electronic one was based on the clock used by ATV, I cannot verify this, but the designs
do seem to correspond.
