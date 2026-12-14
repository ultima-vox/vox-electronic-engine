---
name: polyverse-sound-design
description: Create psychedelic and general electronic sound design using the complete Polyverse VST3 suite in Cubase, including MIDI-triggered pitch freezing, modal filtering, gating, CV and spatial effects.
---
# Polyverse sound design
Owner reports all Polyverse plugins installed. Verify actual versions, VST3 availability and licenses locally. Prefer this suite before proposing redundant purchases. Read ../serum2-sound-design/SKILL.md for common safety and rendering workflow; this skill can be invoked independently. Official manuals are linked from https://polyversemusic.com/support/ . Open the matching manual before unfamiliar controls; never invent parameter names or values.

## Plugin playbooks
### filterverse
Three routable filter/effect slots; eight modulation sources; serial/parallel combinations.
- Recipe: Start with Serum noise/FM or pluck. Audition Robo Comb or Double-Slit with bounded resonance; modulate cutoff using sequencer or envelope follower. Map Meta Knob to cutoff and wet balance. For progressive transitions use slow automation and preserve dry bass. Verify peaks at maximum resonance.
- Vendor: https://polyversemusic.com/products/filterverse/

### supermodal
Modal resonator plus SVF; model morph, decay, damping, partials and modulation.
- Recipe: Excite with short noise/percussion; select a model, tune resonant output to project key where appropriate, shorten decay and morph between modes. Render Forest organic clicks and metallic impacts. Check self-oscillation and tails.
- Vendor: https://polyversemusic.com/products/supermodal/

### i-wish
MIDI-triggered pitch freezer using short loops of incoming audio.
- Recipe: Insert on vocal/noise/drum audio, create MIDI track routed to effect if exposed by Cubase; verify note-triggered capture and release. Sequence notes in key with varied capture timing; render robotic fills and pitched stutters. Compare dry/wet and note pitch; do not assume ordinary audio-only insertion triggers freeze.
- Vendor: https://polyversemusic.com/products/i-wish/

### manipulator
Granular pitch/formant/harmonic transformation of primarily monophonic sources; MIDI control and up to four voices.
- Recipe: Use monophonic vocal or Serum lead; vary pitch and formant independently, then experiment with Smear, Detune and Stereo. Route MIDI to effect if exposed, test note response before harmony. Render alien phrases and progressive vocal textures. Check intelligibility, pitch and mono fold-down.
- Vendor: https://polyversemusic.com/products/manipulator/

### gatekeeper
Drawable volume envelopes for rhythmic gating and modulation.
- Recipe: Start with a sustained pad or FX loop; draw tempo-aligned gates, smooth edges to avoid clicks, verify triggering. For ducking align envelope with kick rather than claiming audio-reactive compression. For CV use documented routing below.
- Vendor: https://polyversemusic.com/products/gatekeeper/

### comet
Creative reverb for evolving spaces.
- Recipe: Place on FX return; compare short and long decay, automate available space/decay controls for transitions, filter return with host EQ if needed. Print tails, measure peak and check masking; avoid washing out kick and bass.
- Vendor: https://polyversemusic.com/products/comet/

### wider
Stereo widening processor.
- Recipe: Apply to upper-frequency FX or pads, compare bypass at matched level, measure stereo correlation and mono fold-down; keep low end centered. Do not treat vendor mono-compatibility claims as proof for an entire chain.
- Vendor: https://polyversemusic.com/products/wider/

### filtron
Digital filter with CV input.
- Recipe: Use on acid/pluck/noise, automate cutoff and resonance; test CV only if sidechain input and installed controls are confirmed. Render sweeps and compare peak levels across modulation range.
- Vendor: https://polyversemusic.com/products/filtron/

## Cross-plugin CV (Filterverse manual p.116)
Use Gatekeeper CV Output on a dedicated audio track, route to Filterverse sidechain, select MIDI/CV modulation source and Sidechain CV L/R. Keep CV out of audible mix; verify host mute/routing does not suppress the sidechain. For regular audio use envelope follower. If unavailable, use internal sequencer or host automation. Test with a simple modulation before complex chains.

## Chains
- Forest: noise -> Supermodal -> Filterverse -> Comet return.
- Hi-Tech: percussion -> I Wish with MIDI micro-edits -> Gatekeeper -> short Comet tail.
- Darkpsy: monophonic source -> Manipulator -> Filterverse -> controlled spatial return.
- Progressive Psy / Progressive Trance: Serum pad -> Filterverse slow movement -> Gatekeeper subtle pulse -> Comet; Wider only where mono check passes.
- Industrial / ambient: resonant percussion or sustained source -> Supermodal -> Manipulator or I Wish -> Comet.

## Deliverables
Save preset/state, MIDI trigger track, routing and dry/wet renders. Record exact observed controls, modulation depths, tempo, key, plugin versions, peak/RMS, stereo/mono checks and any unavailable metrics. Test reopen and recall; no claims of listening without actual listening capability. Follow single-GUI-owner handoff contract in ../references/handoff.md.

## Independent plugin selection (mandatory)
Every VST is an independently selectable sound-design tool. Start with the minimum sufficient plugin set; a single instrument or effect is a valid complete design. Audio effects require a suitable input source, which may be an existing sample, recording, noise or rendered audio rather than Serum. All multi-plugin recipes are optional examples, never mandatory stages. For directed tasks choose tools according to sonic intent. For exploratory tasks freely combine, reorder, resample and modulate plugins without requiring prior justification for each experiment; curate and document useful results. Single-plugin alternatives remain valid. Save and validate standalone presets and renders where supported.

## Required sound-design foundations
Read `../references/trance-sound-design-principles.md` before designing sounds. Use its intent-driven workflow, role playbooks, timing and validation rules. Parameter choices must follow sonic intent or a documented exploratory mode, not arbitrary knob turning.
