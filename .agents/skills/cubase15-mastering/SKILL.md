---
name: cubase15-mastering
description: Perform evidence-driven stereo premaster analysis, transparent or creative mastering and quality-controlled delivery in Cubase Pro 15 on Windows.
---

# Cubase Pro 15 — Mastering

## Trigger
Use for mastering a final stereo premaster or producing alternate mastering versions. Read `../references/handoff.md` and `../references/genre-profiles.md`. This skill is independent of the unfinished in-house mastering engine.

## Preflight
1. Confirm real access to Cubase GUI/audio tools; check plugins and license inventory. A skill alone does not grant desktop control or the ability to hear.
2. Start from immutable source stereo file and versioned Cubase mastering project copy. Confirm integrated mix is truly finished; no external linked FX missing.
3. Capture format, sample rate, channels, target platforms and explicitly provided delivery limits. Compare references **level-matched**, documenting differences.
4. Use Cubase Pro 15's Loudness Meter, spectrum analysis, Statistics, SuperVision and Mixdown as available; where independent offline tooling exists, cross-check. Do not fabricate numbers or suggest Cubase has measured something not actually measured.

## Analysis -> processing -> verification
1. Measure integrated and short-term LUFS, LRA, sample peak, true peak, RMS/crest factor, stereo correlation, spectral shape, low-frequency mono and clipping using tools that genuinely exist. If a metric cannot be measured, disclose that.
2. Diagnose actual, repeatable issues rather than auto-EQing toward a genre-average curve. Preserve intended dynamics and low end.
3. Construct minimal signal chain as justified: corrective EQ, dynamic EQ/multiband if necessary, tasteful saturation/compression, stereo correction, true-peak limiting, metering. Avoid broad stereo processing of subs.
4. Produce conservative and louder alternate passes only when justified; choose loudness/TP targets based on user specification, format and distortion tradeoff. LUFS targets are not an artistic success metric.
5. Export WAV (appropriate sample rate/bit depth; apply dither only when reducing bit depth, at the end), leave original untouched. Verify exported file peak/TP/LUFS, clipping, channel layout, duration/tails, silence, metadata if needed.
6. Write `master-report.md`: source fingerprint/path, revision, full chain and settings, reasons, before/after measured numbers and method, unresolved issues and owner-listening checklist.

## Stop conditions
- Missing premaster/target, unreadable render, unexpected clipping/silence, expired demo plugin, missing state/automation, no reliable metering or GUI control: report and use manual guidance or offline analysis; do not claim completion.
- Do not silently apply mastering to individual stems when user requested stereo mastering.
