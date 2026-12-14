---
name: cubase15-mixing
description: Arrange, organize, route, balance, automate and mix electronic music in Cubase Pro 15 on Windows; hand off a documented premaster.
---

# Cubase Pro 15 — Production and Mixing

## Trigger
Use for assembling a song from MIDI/presets/stems, mixing, routing, sidechain, automation, creative inserts, gain staging, stems and premaster exports. Read `../references/genre-profiles.md`, `../references/fx-plugins.md` and `../references/handoff.md`.

## Preflight
1. Verify installed Cubase edition/version, actual GUI/host control and project path. Never imply remote desktop access without a successful action probe.
2. Inventory project, bus routing, sample rate, tempo map, instruments, missing assets and plugins; create versioned copy before writes.
3. Work in a single GUI session/agent at a time; no simultaneous modifications from sound-design and mastering agents.
4. Establish delivery: full mix, loop, stems, reference A/B and optional alternate FX version.

## Build and mix
1. Import all assets and confirm bar alignment, tempo, key and mono/stereo types. Create labeled folders/groups for kick, bass, percussion, leads, atmos/FX and returns.
2. Build arrangement, set gain and pan, reserve space for kick/bass, confirm phase and mono before adding stereo FX.
3. Set sub and kick timing by analysis and audio evidence. Sidechain may be configured manually where necessary; log route. **Do not assume Render in Place preserves external sidechain behavior**: verify rendered audio against live playback.
4. Check spectral masking and dynamic interactions; fix source/arrangement conflicts before excessive EQ, then use corrective EQ, compression or dynamic ducking as needed.
5. Use creative FX selectively (Infiltrator 2, Kilohearts, Polyverse, Portal, Fragments, stock tools). Keep parallel sends, wet/dry control and print dependency-sensitive effects as audio.
6. Automate transitions, filters, atmosphere, reverb tail and momentary glitches by section; preserve headroom and transients.
7. Render reference and premaster with no unintended clipping, limiting or loudness normalization unless specifically requested. Export versioned stems if needed.
8. Reimport or measure deliverables, check duration, levels, unexpected silence, stereo compatibility, tails and missing FX.

## Handoff
Write `mix-handoff.md` with project copy location, source inventory, sample rate/bit depth, tempo/key, group/bus map, plugin + version/license list, unresolved dependencies, arrangement notes, mix revision, premaster path and genuine measured peak/RMS/LUFS/TP (mark missing values explicitly). Never pretend to have judged the artistic result by listening.
