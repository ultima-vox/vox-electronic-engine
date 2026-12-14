---
name: infiltrator2-sound-design
description: Design reproducible rhythmic, spectral, time-domain and psychedelic FX with Devious Machines Infiltrator 2 in Cubase 15 on Windows.
---
# Infiltrator 2 sound design

## Sources
- Manual: https://deviousmachines.com/manuals/Infiltrator%20Manual.pdf (routing p.10, sequence p.30).
- Effects: https://deviousmachines.com/2022/09/19/infiltrator-2-new-features/
- Macros: https://deviousmachines.com/2023/02/17/infiltrator-2-2-update/
- Versions and demo restrictions: https://deviousmachines.com/infiltrator-downloads/
Consult the matching installed version's manual before unfamiliar controls. Read ../references/handoff.md and ../references/genre-profiles.md. Work independently or with Serum and Polyverse skills.

## Preflight
Verify installed VST3, version, license, GUI control, tempo map, source and working copy. Demo emits intermittent white noise: never approve demo renders as final. Preserve dry source. If GUI unavailable provide patch instructions instead of claiming execution.

## Architecture and workflow
- Ten serial effect slots; master drive can precede or follow slots; master compressor follows processing. Start with master processing bypassed where possible.
- Each slot has a primary modulation curve and additional assignable modulation. Set base value, depth, timing and destination deliberately. Distinguish timeline-synced cycling, audio-triggered one-shots and MIDI/sequence retriggering.
- The 32-step sequencer switches slots independently; simultaneous enabled slots remain serial, not parallel. Set speed, loop region, slot patterns and switching crossfade; verify alignment with DAW bars and tempo changes.
- For MIDI triggers create a MIDI track targeting the effect if Cubase exposes it. Verify a single note before programming patterns. MIDI CC output to other plugins is host-dependent; use host automation if unsupported.
- Use up to eight macros on supported versions; map bounded ranges for intensity, movement, glitch density, spectral transformation, space and mix. Test minimum/maximum and save mappings.
- For pitched effects use available pitch snapping and project scale when appropriate; verify pitch from rendered audio.
- FFT modules can introduce latency and smear transients. Verify delay compensation, playback versus offline export, bypass and timing. Do not disable compensation merely to make a render align.

## Recipes (proposed starting points, not factory presets)
| Role | Source and ordered processing | Timing / verification |
|---|---|---|
| Forest squelch | Serum noise/FM -> Formant B -> Comb -> short delay | Trigger on notes; vary curves; check resonant peaks |
| Darkpsy spectral mutation | noisy stab -> FFT Twist or Mirror -> Scatter -> distortion | Alternate slots over a phrase; keep dry low end |
| Hi-Tech microfill | percussion -> Looper -> Reverse or Varispeed -> gate | Start at 1/16 or 1/32 step speed; activate only selected steps; check clicks and timing |
| Full-On zap | short pitched lead -> resonant filter -> pitch modulation -> delay | One-shot curve; keep kick/bass clear |
| Progressive Psy | pluck/arp -> Dual Filter -> subtle Smear -> diffuse space | Slow movement across 4–16 bars via automation; sparse glitches |
| Progressive Trance | pad -> subtle spectral Spread -> Reflect or Void | Long transitions; keep dry melodic clarity |
| Goa / Tech Trance | acid riff -> filter -> drive -> rhythmic delay | Tempo sync; preserve note articulation |
| Ambient | sustained source -> FFT Stretch or Smear -> Void | Long tails, controlled feedback and mono checks |
| Industrial / DnB | drum loop -> Corrupt or Lofi -> drive -> rhythmic gating | Parallel dry track if needed; preserve attacks |

Choose modules actually present; avoid stacking all ten slots without purpose. For Polyverse integration use Serum -> Filterverse/Supermodal -> Infiltrator for rhythmic edits, or Infiltrator -> Comet for spatial tails. Compare alternative ordering at matched level. Never assume CV/MIDI inter-plugin routing without testing.

## Validation and delivery
Render dry and wet one-shots, 4–16 bar loops and tails. Test start at bar 1 and mid-project, repeated playback, offline export and reopen/recall. Log plugin version, slot order, exact observed settings, curves, sequencer grid, macro mappings, MIDI routing, latency and source BPM/key. Measure peak, RMS, crest, stereo correlation, mono fold-down, spectral changes, timing and unexpected silence where tools permit. Mark missing metrics not measured. Check clipping, demo noise, switching clicks and tails. Save native preset and Cubase state; hand off to mixing with dry/wet WAV and report. Human owner judges musical quality; never claim listening based on measurements.

## Independent plugin selection (mandatory)
Every VST is an independently selectable sound-design tool. Start with the minimum sufficient plugin set; a single instrument or effect is a valid complete design. Audio effects require a suitable input source, which may be an existing sample, recording, noise or rendered audio rather than Serum. All multi-plugin recipes are optional examples, never mandatory stages. For directed tasks choose tools according to sonic intent. For exploratory tasks freely combine, reorder, resample and modulate plugins without requiring prior justification for each experiment; curate and document useful results. Single-plugin alternatives remain valid. Save and validate standalone presets and renders where supported.

## Required sound-design foundations
Read `../references/trance-sound-design-principles.md` before designing sounds. Use its intent-driven workflow, role playbooks, timing and validation rules. Parameter choices must follow sonic intent or a documented exploratory mode, not arbitrary knob turning.
