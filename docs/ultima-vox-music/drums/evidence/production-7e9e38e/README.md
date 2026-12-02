# WIP native Drums captures

Linux Debug native production components built from code commit `7e9e38e06ccfd6247eb5e26dd3a1c0cd93d2f319`, with Xvfb/Openbox. Names identify real workspace views and pad states; pressed is a test fixture, actual-hit follows an audio-processed audition. Captures demonstrate current appearance, not visual acceptance. Generator and preset captures are at 1040×700. Library capture is the native user-style library; it does not prove every library state.

The raw logs report zero explicit failures for smoke, workspace and sample suites, but contain respectively 707, 22613 and 800 JUCE assertions from the Linux message queue. No audio-format leak-detector messages occurred in these runs after replacing the static format manager with a decode-local manager. Linux is supplementary; no Windows/HiDPI/Cubase validation is implied.
