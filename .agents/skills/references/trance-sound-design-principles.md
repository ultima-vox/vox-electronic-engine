# Trance sound design principles and decision framework

## Mandatory intent-driven workflow
Before touching controls, define role, source, genre, tempo/key if relevant, target envelope, pitch, spectral character, movement, stereo placement, duration and context. If user supplies a reference, describe only observable/measured attributes; do not claim listening without capability. Distinguish technical requirements from artistic hypotheses. Choose synthesis method and explain parameter-to-result relationship. Establish baseline, change related parameters deliberately, render, compare level-matched, retain useful variants. Randomization and complex chains are welcome in explicit exploratory sessions; constrain unsafe feedback/output, preserve seed/state when available, curate results rather than randomizing indiscriminately. Single-plugin designs are equally valid. Never require prior justification for each exploratory knob change.

## Synthesis foundations
Sine: fundamental; triangle: predominantly odd harmonics with faster rolloff; square: odd harmonics at ideal 50% duty; saw: rich integer harmonics; noise: broad excitation. Wavetable position changes spectrum. FM/PM creates sidebands depending on carrier/modulator ratio and index; noninteger ratios often inharmonic. Ring modulation creates sum/difference components. Subtractive filtering shapes existing spectrum; resonant/modal filtering emphasizes modes; granular processing rearranges short audio grains. Distortion adds harmonics/intermodulation; oversampling can reduce aliasing where supported. ADSR shapes amplitude or other destinations; sustain is a level, not duration. LFO rate, shape, phase, depth, polarity and retrigger determine motion. Distinguish tempo sync and free-running modulation. Unison/detune can cause beating and mono cancellation. Oscillator phase/retrigger affects repeatability; verify rendered waveform rather than assuming a setting guarantees alignment.

## Role playbooks (starting hypotheses, not presets)
| Role | Design method | Acceptance |
|---|---|---|
| Psy rolling bass | saw or other harmonically rich source, low-pass with short envelope, stable retrigger where useful, controlled saturation; note length and envelope relative to kick and grid | repeatable low end, no unintended gaps/overlap, check kick+bass summed waveform and spectrum, no blanket phase inversion |
| Progressive bass | rolling/offbeat or syncopated according to arrangement, controlled filter movement, optional upper harmonic layer | groove and pitch fit, stable sub |
| Acid | saw/square, resonant low-pass, envelope accents, glide/legato where appropriate | articulation, bounded resonance |
| Pluck | fast attack, short amplitude/filter decay, harmonic source, optional delay | clear attack and rhythmic placement |
| Supersaw/lead | detuned saw voices, controlled spread, filter and amplitude envelopes, optional glide/vibrato | melody intelligible, mono fold-down, avoid excessive beating |
| Pad | slow attack/release, evolving wavetable/filter, independent slow modulation, optional diffusion | smooth transitions, no low-end masking, tails fit arrangement |
| Arp | pitched patch with short envelope and sequenced notes; delay subdivisions chosen for groove | pitch/key and rhythmic alignment |
| Psy squelch/zap | FM/PM, pitch envelope, resonant/formant/comb filtering, optional distortion | intentional transient and spectral motion, bounded peaks |
| Forest organic FX | noise or recorded excitation, modal resonance, asymmetric modulation, granular variation | distinct events, controlled resonance and density |
| Hi-Tech glitch | rhythmic audio, stutter/reverse/pitch/time processing, short gates | grid accuracy where intended, no accidental clicks |
| Riser/downlifter | noise or tonal source, directional pitch/filter/amplitude motion over defined bars | arrives at transition, no unwanted tail or peak |
| Impact | transient plus optional tonal/noise tail; layer only if useful | transient clarity, tuning where tonal, no clipping |
| Atmosphere/drone | sustained or granular source, slow modulation and space | controlled spectrum, mono compatibility, deliberate tail |

## Timing and pitch
Quarter-note duration = 60000/BPM ms; sixteenth = 15000/BPM ms. At 145 BPM sixteenth ~103.45 ms, not a prescribed bass envelope. Use actual tempo map, note lengths and kick tail. Equal-tempered frequency = 440*2^((MIDI note-69)/12) Hz for A4=440; verify tuning reference. Do not force atonal FX to a key. Delay subdivisions and modulation rates follow musical purpose. Avoid universal EQ cutoffs, LUFS targets, envelope values or phase offsets.

## Controlled experiment
Create baseline plus meaningful alternatives (e.g. FM index, filter topology, envelope timing). Record source, hypothesis, actual parameters, macro mapping, seed if supported, render and observations. Compare matched loudness; measure peak/RMS, spectrum, envelope, timing, pitch for tonal sounds, correlation and mono fold-down where applicable. Measurements are technical evidence, not proof of musical quality. Evaluate in isolation and in arrangement if available. Human owner auditions. Stop on missing host access, license or unsafe feedback; supply reproducible manual instructions instead.

## Preset deliverables
Native preset/state when supported, dry/wet WAV, MIDI if relevant, tempo/key, exact observed plugin/version, routing, parameter settings, macro names and ranges, dependencies, measured results, recall test and listening checklist. Preserve originals. Follow handoff.md.
