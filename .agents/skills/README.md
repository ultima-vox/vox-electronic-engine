# Vox Music Production Skills for Codex (Windows / Cubase Pro 15)

Three **independent** skills: `serum2-sound-design`, `cubase15-mixing`, `cubase15-mastering`. They can be used separately or handed off sequentially. The repo's root `AGENTS.md` governs engineering work; these skills govern DAW production tasks only. Never change Rack/DSP source during a music session unless explicitly requested.

## Workflow
1. Sound design: create patches, render dry and wet examples, write `sound-design-handoff.md`.
2. Production and mixing: build/organize Cubase project, render premaster, write `mix-handoff.md`.
3. Mastering: analyze premaster, process from a preserved copy, export masters and `master-report.md`.
4. Human approval: owner listens and judges musical quality. No agent may claim to have listened when it only measured waveforms.

**One agent controls a Cubase GUI session at a time.** Other agents may research, analyze offline WAV files or prepare reports, but must not concurrently click, type into or modify the same project. Never assume desktop Computer Use works without a successful local capability probe.

## Required invariants
- Never touch the original Cubase project or audio; create versioned working copies and record source paths.
- Inventory actual plugins and licenses before any assignment. Missing plugins: use available alternatives or request installation; do not pretend you loaded them.
- Respect project sample rate, time signatures, key, tempo map, routing and reference track provenance.
- Always keep dry sources, wet renders, preset/state and plugin list; avoid destructive overwrite.
- Render with tails, check clipping, unexpected silence and plugin failures. Compare rendered audio with meaningful, level-matched metrics.
- Do not invent LUFS, stereo phase, spectral values, sonic impressions, command output or completed GUI actions.
- Do not mandate a generic loudness target; use an explicit delivery specification or report the proposed target and rationale.
- The Cubase host, 3rd-party plugins and user-installed tools are external; nothing here grants UI/audio I/O access.

## Shared references
- [Genre profiles](references/genre-profiles.md)
- [FX plugin registry, installation links and recipes](references/fx-plugins.md)
- [Handoff contract](references/handoff.md)

## Official documentation
- Cubase Pro 15: https://www.steinberg.help/r/cubase-pro/15.0/en
- Serum 2 manual: https://xferrecords.com/web-manual/serum-2/welcome
- Cubase spectrum analysis: https://www.steinberg.help/r/cubase-pro/15.0/en/cubase_nuendo/topics/audio_functions/audio_functions_spectrum_analyzer_t.html
- Cubase Loudness Meter: https://www.steinberg.help/r/cubase-pro/15.0/en/cubase_nuendo/topics/loudness/loudness_meter_r.html
- Cubase Audio Mixdown: https://www.steinberg.help/r/cubase-pro/15.0/en/cubase_nuendo/topics/export_audio_mixdown/export_audio_mixdown_to_audio_files_mixing_down_t.html

## Vox Sound Design Handbook
See [Handbook](handbook/README.md) for learning exercises, recipe registry and evidence levels. Use it for sound design and future Vox instruments; do not treat proposed recipes as tested presets.
