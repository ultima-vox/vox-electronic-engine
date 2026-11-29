# EC1 — Windows Engineering Candidate: FX gain calibration + UI-note lifecycle hardening

Date: 2026-11-27 · Branch: `arena/2cb75bdc-vox-electronic-engine` (base `2e6b0c7`, prior tip `54a7eb7` = PR #171 head)
Engineering commit: recorded in `RELEASE_LEDGER.md` and the branch push (see ledger entry below).
Scope directive: TL 7240805688 (P0) — calibrated gain staging for all 12 sound families + MIDI lifecycle/queue robustness, delivered as ONE integrated candidate. No new UI redesign cycle; no visual-direction change.

## 1. Calibrated gain staging (NoiseRiser.h)

**Problem.** Final staging was `l*0.055` (`render()`, was :441–442). Bare-family renders measured
-25…-37 dBFS peak; the frozen 232-recipe inventory rendered at median peak **-42.6 dBFS**
(authored rows) — far below musical usability.

**Method.** Calibrated at the bare-family level (single layer, note 60, velocity 1, 48 kHz,
default program), because review recipes are multi-layer blends of the same 12 bare families:

1. Master staging `0.055 → 0.25` (constant gain — crest/dynamics untouched by construction).
2. Per-family output trims `familyOutputTrim(NoiseFamily)` applied identically to the voice
   sample path (`:928` region) and the grain path (`grainGain`, granular), so both mix routes
   share one calibration. Constants (linear, dB in comment):

| family | trim | dB | | family | trim | dB |
|---|---|---|---|---|---|---|
| riser | 0.7943 | -2.0 | | squelch | 1.0593 | +0.5 |
| downlifter | 0.6761 | -3.4 | | metallic | 1.8408 | +5.3 |
| shepard | 0.7079 | -3.0 | | texture | 1.0000 | 0.0 |
| impact | 0.6460 | -3.8 | | formant | 1.9504 | +5.8 |
| whoosh | 0.7079 | -3.0 | | glitch | 0.9120 | -0.8 |
| laser | 0.7499 | -2.5 | | granular | 2.0893 | +6.4 |

3. **Polyphony headroom, measured (not assumed):**
   - 8 simultaneous bare full-gain voices (mixed families): **-5.3 dBFS** sum.
   - Dense same-family worst case (4 layers × 8 voices, benchmark fixture): riser -4.1,
     downlifter -3.5, laser -2.2 dBFS … all unclipped; impact initially **1.56 (+3.9 dBFS,
     clipping)** → impact trim re-set to -3.8 dB → dense stack lands **0.83 (-1.6 dBFS)**.
   - Saturated granular (64-grain pool, 4L×8V): -13.6 dBFS — the pool cap bounds the sum.
   - No limiter anywhere — pure calibrated gain design.

**Before/after (frozen 232-recipe inventory, measured float renders, `suite_fx_gain_staging_tests`):**

| metric | before (54a7eb7) | after (EC1) |
|---|---|---|
| authored peak p50 | **-42.6 dBFS** | **-30.1 dBFS** (+12.5 dB) |
| ALL peak p10/50/90 | -50.0 / -42.5 / -35.1 | -35.2 / -30.1 / -24.3 |
| ALL activeRMS p50 | -58.9 dBFS | -46.3 dBFS |
| impact p50 | -38.1 | -28.2 |
| riser p50 | -41.7 | -29.7 |
| fall p50 | -43.9 | -31.7 |
| sweep p50 | -43.9 | -32.5 |
| zap p50 | -39.5 | -27.7 |
| rhythm p50 | -41.2 | -27.1 |
| atmosphere p50 | -46.5 | -32.1 |
| stinger p50 | -43.3 | -30.8 |
| silence / overload | 0 / 0 | 0 / 0 |
| missingAssets / legs | 0 / 30-30 | 0 / 30-30 |
| headroom gate (maxPeak ≤ 0.5623 = -5 dBFS) | pass | pass (loudest recipe -16.6 dBFS) |

Raw TSVs: `gain_before.tsv` / `gain_after.tsv` (logs alongside). Frozen parameter set (232 IDs),
state compatibility and asset inventory untouched — the change is output staging only.

## 2. UI-note lifecycle / queue robustness (TL 7240805688)

Engine (`NoiseRiser.h`):
- **Ticket reconciliation**: `releaseUiNotes()` / `discardUiNotes()` now call
  `reconcileUiTickets()` (UI ticket domain only: `released = issued`). A boundary that
  terminates UI voices can no longer leave outstanding tickets for a later same-pitch
  key-up to mispair with. Host MIDI (16×128 keys) untouched; CC123/120 `allSoundOff`
  already cleared both domains.

Processor (`Processor.h/.cpp`):
- **Fail-closed overflow (source-wide cancel/epoch)**: the release latch is REMOVED
  (`uiReleaseLatchLow_/High_` deleted). A push into a full ring now fails closed for both
  kinds (counted drop) and schedules `uiCancelPending_`. The cancel boundary bumps
  `uiGeneration_` (epoch) so every queued event — including releases — goes stale, flushes
  the ring, and releases all UI voices gracefully (`engine_.releaseUiNotes()`), which
  reconciles tickets. Rationale: latch coalescing collapsed multiple releases and drained
  AFTER concurrently appended note-ons (ordering inversion); cancel/epoch cannot reorder
  anything.
- **Generation checked on note-offs too**: the UI drain drops stale-generation events of
  BOTH kinds — a release queued before an epoch boundary can no longer consume a ticket
  issued after it.
- **Bounded per-callback drain**: the unbounded `while(uiNotePop)` is now capped at
  `uiNoteCapacity` (64) pops per block; leftovers drain on subsequent blocks. A concurrent
  editor flood cannot spin the audio thread unboundedly.
- **Offline transition audit**: offline branch discards UI voices (`discardUiNotes`, now
  ticket-reconciled) and flushes the queue; the epoch bump lives in `setNonRealtime` (both
  edges) and the cancel consume. Post-FX tails across the transition are preserved by
  design and pinned by the existing test "offline bounce keeps audio tails without lighting
  the live indicator" (`FxProcessorTests`) — no unrelated host sound is cleared.

Tests (`FxUiWorkspaceKeyboardTests.cpp`):
- Overflow section rewritten to fail-closed semantics: saturation counted, note-off at
  capacity ALSO fails closed (cancel scheduled), post-boundary fresh press/release pairs in
  wire order.
- NEW `checkProcessorLifecycleBoundaries()`: same-pitch saturation → cancel → fresh
  same-pitch press/release; release queued across an epoch boundary cannot strand the fresh
  post-boundary voice; offline round trip same pitch; host ch16 unaffected by editor cancel
  AND UI overflow cancel; host ch16 all-notes-off retires its own voice.
- Permanent calibrated-staging regression (`FxFamilyDifferentiationTests.cpp`): every bare
  family peak inside [-22, -6] dBFS + eight-voice sum ≤ 0.5623 headroom floor.

Reference mirrors updated to the defined staging (DSP transcription unchanged, constants
shared by definition): `FxNoiseRiserReference.h` (`sum * (0.25 * 0.7943)`) and
`FxSampleGranularTests.cpp` (`*.055 → *(0.25*familyOutputTrim(granular))`).
`FxCallbackBenchmark` dense stacks: **0 bound failures** (was 353, all impact-clip).

## 3. Regression status

- Full `ctest`: **80/80 passed** (log: `ctest_full_ec1.log`), including provenance,
  golden/legacy drums, UI render, automation, file export, runtime stress, effects tails.
- vox-ui shared sources: **zero delta vs `54a7eb7`** this cycle (PROVENANCE hashes valid;
  suite_provenance green) → VOX Drums / VOX Synth visual/functional regression exposure is
  nil by construction; per directive no new screenshot matrix was run.
- `WavOptionsPanel` "DBG wav resized" fprintf: not present anywhere at `54a7eb7` (cleanup
  item already moot; verified by tree-wide grep).

## 4. Windows candidate checklist

- [x] Calibrated gain staging, before/after measured floats (§1)
- [x] Lifecycle fixes + focused regressions (§2)
- [x] Full suite green with retained logs (§3)
- [x] Exact SHA recorded in `RELEASE_LEDGER.md`
- [ ] Windows Cubase native verification + DPI screenshots (deferred per TL; getchar/printed
  scale is NOT DPI verification)
- [ ] Windows CI dispatch / merge / release — **awaiting TL authorization, not dispatched**
