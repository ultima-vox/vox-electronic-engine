# Single-host multi-agent handoff contract

**Only one operator owns the interactive Cubase session at any moment.** Agents may execute sequentially, or analyze different offline assets in parallel. Do not start simultaneous GUI automation or write the same `.cpr` file from multiple workers.

1. State handoff file path and revision; save and close/flushe the project before transferring control.
2. Handoff includes source paths, output paths, checksum if tooling is available, project sample rate/bit depth/channels, tempo/key, plugin inventory and licenses, state/preset storage, and explicit blockers.
3. Use a fresh project copy at every stage (`sounddesign-rNN`, `mix-rNN`, `master-rNN`). Never overwrite the original.
4. Required real measurements (if measurement tool exists): sample peak, integrated LUFS, true peak, RMS, crest, stereo correlation, spectral distribution. Mark every unavailable field `not measured`; never estimate numeric values.
5. Note host/GUI limitations. Agents cannot claim perceptual listening based only on FFT, levels or screenshots.
6. Report action log (attempted, observed successful, failed), plugin substitutions, wet/dry versions, audio renders, render/recall validation, issue list and next owner action.
7. Mastering can start only after an accepted rendered stereo premaster exists; sound-design can be independently invoked.
8. Fix visible clipping, silence, missing plugin state, non-reproducible routing or unexpected timing before declaring stage complete.
9. Human owner auditions result and accepts/rejects artistic choices. Technical metrics are evidence, not proof of good sound.
