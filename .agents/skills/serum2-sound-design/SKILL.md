---
name: serum2-sound-design
description: Design and document reproducible Serum 2 and third-party VST3 sounds, psy FX, leads, basses, pads, atmospheric transitions and glitches for electronic music in Cubase 15.
---

# Serum 2 & VST3 Sound Design — Windows

## Trigger
Use when user asks to make or edit sound/preset, psychedelic FX, synthesis, samples, risers, bass, leads, atmospheres, or genre-specific effects. Works standalone without Cubase if an instrument host and rendering path are verified. See `../references/genre-profiles.md`, `../references/fx-plugins.md` and `../references/handoff.md`.

## Startup
1. Inspect available local control methods (actual desktop-control capability, MIDI, host scripting); do not claim to click or listen without observing a successful test. If GUI control is unavailable, supply exact operator steps / reproducible patch specifications.
2. Inventory available instruments and **licensed** effects; record exact plugin names, versions and VST3 state. Do not silently substitute unavailable plugins.
3. Collect or infer only from the actual project: tempo, key, genre/subgenre, use-case, reference and requested deliverable. Ask only when essential.
4. Save an unchanged project/preset backup. Use dedicated sound-design workspace, versioned paths.

## Patch construction
1. Define role and target: transient, pitch center, envelope, spectral evolution, rhythmic subdivisions, stereo width, movement and available headroom.
2. Choose Serum 2 oscillator/source mode supported by installed build; initialize or document baseline; set tuning, voicing, phase/randomization, envelopes and LFOs. Map performance macros.
3. Establish **dry** sound first. Print reproducible parameter values only when genuinely observed. Keep bass and kick fundamentals controlled and avoid unnecessary random stereo width in the sub.
4. Add FX as separate stages, with documented order and mix: filtering/resonance, frequency or pitch shift, distortion, granular/time stretching, stutter/gating, spatial tails.
5. Where useful run two or three distinct hypotheses (e.g. formant zap, granular swarm, metallic glitch) rather than many arbitrary presets. Use `fx-plugins.md` for install links, recipes and alternatives.
6. FX movement should be musically synchronized unless intentionally free-running; automate wet/dry, feedback, filter cutoff and stereo placement; preserve dry transients when required.
7. For psytrance: avoid blindly using one bass pattern across Full-On, Progressive Psy, Forest, Darkpsy, Hi-Tech and Goa. Read genre-specific differences. For non-psy, design clean evolving textures, percussion transformation, melodic motifs and soundscapes as appropriate.
8. Save native preset + DAW track state, render one-shots / loops (dry and wet), check tails and clipping. Never assume preset serialization or 3rd-party GUI parameter control is stable without a recall test.

## Verification and handoff
- Measure actual rendered duration, peak, RMS, obvious silence and channel imbalance; spectral bands/stereo correlation when tooling is available. Label unavailable measurements as `not measured`.
- Check loop alignment, tail cutoff, mono compatibility and tonal masking with expected kick/bass.
- Write `sound-design-handoff.md`: source names, paths, key, BPM, MIDI, preset format, plugin + version/license, chain/order, macros, render specs, measured results, missing dependencies and next-step notes.
- Owner evaluates musical taste. Agent only reports heard perception if a real authorized listening tool exists; never substitute FFT for listening.

## Owner's preferred FX suite
The owner reports all Polyverse plugins installed. Load `../polyverse-sound-design/SKILL.md` for Filterverse, Supermodal, I Wish, Manipulator, Gatekeeper, Comet, Wider and Filtron. Verify local inventory; prefer these tools before suggesting purchases.

## Infiltrator 2
When available, load `../infiltrator2-sound-design/SKILL.md` for sequenced glitches, spectral FX, time manipulation and cross-plugin chains. Verify license and version; do not assume installed.

## Independent plugin selection (mandatory)
Every VST is an independently selectable sound-design tool. Start with the minimum sufficient plugin set; a single instrument or effect is a valid complete design. Audio effects require a suitable input source, which may be an existing sample, recording, noise or rendered audio rather than Serum. All multi-plugin recipes are optional examples, never mandatory stages. For directed tasks choose tools according to sonic intent. For exploratory tasks freely combine, reorder, resample and modulate plugins without requiring prior justification for each experiment; curate and document useful results. Single-plugin alternatives remain valid. Save and validate standalone presets and renders where supported.

## Required sound-design foundations
Read `../references/trance-sound-design-principles.md` before designing sounds. Use its intent-driven workflow, role playbooks, timing and validation rules. Parameter choices must follow sonic intent or a documented exploratory mode, not arbitrary knob turning.
