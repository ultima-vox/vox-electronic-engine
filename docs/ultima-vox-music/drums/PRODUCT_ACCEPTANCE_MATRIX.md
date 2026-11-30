# VOX Drums: developer product acceptance ledger

This is a developer traceability assessment for #127, #135 and #136, not TL sign-off. The PR remains Draft/HOLD: the product and Windows gates below are open. The starting code baseline for this package was `17b3b9dde26784bd9948a555c2cdf5397198636a`; the screenshots and tests are from the follow-up tree containing this ledger. The published PR head and its CI runs identify the exact reviewable revision.

| Area | Present in production editor / implementation | Still open |
|---|---|---|
| Workspace, pads, Step | Actual SuiteEditor hosts the workspace, 16 pad controls, sequencer, Inspector and mixer; selection, step edit and Undo have executable coverage. | Hardware-reference visual quality and interaction acceptance are not established. Pads at compact width are narrow; typography and hierarchy remain dense. |
| Generator | Visible Generator shortcut opens the tool; Generate Pattern and Generate Song produce content. The production-editor test exercises generation, inspecting/editing and Undo. | A full musician listening evaluation in Cubase is outstanding. Automated pad triggering is not proof of song playback in a host. Explicit factory-settings recall supplies eight amounts and seed for the selected factory style with Undo/Redo, plus a suggested tempo range. The Generate actions advance the seed before use; recalling settings does not itself reproduce the factory Pattern/Song example. A separate browsable generator-preset category and broader content/visual acceptance remain open. |
| Presets | Visible Presets shortcut; Kit, Pattern and Song factory entries can be loaded, and Undo Load restores project state in the production-editor test. Factory rows show listening/release status. | Catalog is examples, not a completed, auditioned release library; see counts below. A Pattern example does not load its associated kit or persist style identity. |
| Song / MIDI | Song lengths 16, 32 and 64, Generate Song, and whole-song MIDI snapshot rendering are covered. Generated MIDI is parsed and contains note events reaching the final generated 4/4 bar. | Real OS drag/save dialog and Cubase import/playback at each length remain host acceptance tasks. Four/eight-bar songs are not represented by the current Song model. |
| Sound and sample editing | Sound/Inspector and sample-related controls exist; existing tests cover portions of state and file handling. | A complete musician workflow and real licensed acoustic content, particularly Rock/Metal, remain unverified. |
| Mixer / outputs | Mixer is present with pad and output controls; processor architecture retains nine outputs. | Visual, routing and interaction acceptance in the target DAW is still required. Compact width requires scrolling. |
| Docks, layout and focus | Menu-based tool placement, resizable workspace and layout persistence exist and have automated coverage. | The reference's direct drag/drop docking preview and rejection behavior are not demonstrated by this package. Keyboard/focus, clipping and display scaling need actual host verification. |
| Visual reference #135 | The current UI has a dark chassis, highlighted controls and dial treatment; actual component snapshots are linked below. | It does not establish the requested hardware finish: the compact pad faces are narrow/flat compared with the large tactile square rubber pads, and the layered chassis, metallic controls and recessed faders need further visual work. Do not treat these captures as visual approval. |

## Production-editor captures

These PNGs are JUCE component snapshots of `DrumsProcessor::createEditorAndMakeActive()` and the real `SuiteEditor`/`DrumsWorkspace`, rendered on Linux at the listed outer pixel dimensions. They are not Windows screenshots, native-window scaling evidence, Cubase screenshots, or human visual approval. Generator and preset captures use the real editor after opening those tools; the preset capture scrolls to show the explicit Rock/Metal status.

- [1040×700](evidence/product-acceptance/production-1040x700.png)
- [1280×720](evidence/product-acceptance/production-1280x720.png)
- [1440×900](evidence/product-acceptance/production-1440x900.png)
- [1600×1000](evidence/product-acceptance/production-1600x1000.png)
- [Generator at 1040×700](evidence/product-acceptance/production-generator-1040x700.png)
- [Factory readiness at 1040×700](evidence/product-acceptance/production-presets-readiness-1040x700.png)

## Factory catalog and scope

The current UI has **11 factory Kits** (9 listening pending, 2 NOT RELEASE-READY), **23 factory Pattern entries**, **26 factory Song entries** (three original plus 23 style examples), and **0 factory Pad presets**. User files are separate and are not included in these counts. The manifest `products/drums/factory-content.csv` has 63 records: 11 kits, 26 pattern collections and 26 songs, with 53 listening-pending and 10 not-release-ready records. A manifest pattern collection is not the same unit as a UI Pattern entry.

The Generator also exposes 23 typed factory setting examples through the selected style: eight amounts and a seed, with tempo range informational and the paired kit in the tooltip. Recall changes neither kit nor pattern and is undoable; selecting a style alone does not recall its settings. Generator actions deliberately advance the seed, so this is not a claim of exact example reproduction. [Generator action at 1040x700](evidence/hardware-first-pass/factory-generator-1040x700.png) is a Linux production-editor component snapshot, not a Windows/DAW or owner visual-acceptance capture.

The 23 Pattern entries each supply an example A/B pair for the selected slot; the current stored-pattern maximum is four bars. Longer 8/16/32/64-bar single patterns are not representable in this model. The 23 style Song examples are 32 bars; three original family songs are 16 bars. There is no per-style factory set for every requested 16/32/64 length, and 4/8 are outside the current Song model. Independent Generate Song supports 16/32/64; this does not create a complete auditioned preset library.

All factory examples require human listening. Rock and Metal kits are synth sketches, not release-ready acoustic samples; appropriate licensed source material and its verification remain outstanding. The UI now labels factory examples and the two readiness states rather than suggesting that these entries are approved content.

## Automated evidence and outstanding gates

`suite_drums_workspace_tests` uses a fresh processor and real production editor. It invokes the editor's button callbacks and checks generated Pattern content, an audible MIDI-triggered mapped pad, selected-step editing and Undo, Song generation/export snapshots reaching the final bar at 16/32/64, and Kit/Pattern/Song Load→Undo restoring the complete serialized state. It also checks the selected slot, kit and transport mode through the generation workflow. The generated pad audio check does not exercise host sequencer playback. These are Linux automated checks and are not a substitute for Windows, native pointer interaction or DAW acceptance.

The strict Drums real-time gate remains open on the previously reported exact-head Windows CI: p99 exceeded the existing threshold at 96 kHz / 64, 128 and 333 samples. Do not relax thresholds or open duplicate issues. Exact-head Windows build, suites, validator and RT results must be re-established for the published follow-up head. No owner DAW test should be requested until the implementation and required gates are ready.

**Ready for the one final Cubase/REAPER owner pass only when:** the remaining #127/#135 product and interaction gaps have been implemented and independently reviewed, the required #136 factory examples and licensing/listening gates have been resolved or explicitly scoped by the owner/TL, actual Windows VST3 peer and DPI/Tab evidence is complete, and the exact published candidate has passed Windows build, complete suites, validator and the existing strict RT qualification. Until then, do not request another owner build test.

## Hardware-reference implementation tracking (#163, TL 7077976843)

The source is `design/vox-drums-hardware-reference` / `ux-v3/hardware-reference.html` and `HARDWARE_REFERENCE.md`; issue #127 and live bindings remain authoritative. This is an implementation ledger, not visual approval. The following is an incremental first pass; it does **not** satisfy the full redesign directive.

| Reference element / view | Existing component | Change and current disposition |
|---|---|---|
| Nearly square rubber 4×4 rack and distinct select | `PadCell::Face`, `PadCell`, rack viewport in `DrumsWorkspace.cpp` | **Implemented in this pass:** square-proportioned audition faces, rim, recessed rubber, orange selected outline, focus and pressed states; separate selection and actual meter remain. At the minimum dock width the pads remain small; larger playable targets and reference composition require further work. List retains existing interaction and needs visual assessment. |
| Machined dark recessed side chassis | `DrumsDockZone` | **Partial:** gradient and edge treatment added; reference tab/header, split and drag-preview treatments remain outstanding. |
| Metallic rotary knobs | `DrumsDial` | **Partial:** stronger metallic body and highlight retain native input and live parameter mapping. Calibrated reference scale and consistent treatment across all controls need assessment. |
| Recessed vertical faders | `DrumsFader`, `MixerStrip` | **Partial:** recessed groove, metal cap and strip chassis; actual fader/peak bindings retained. Full mixer hierarchy, actual focus/disabled states and all mixer views need assessment. |
| Beatmaking / central Step | `PatternEditor`, `DrumsWorkspace` | **Partial:** recessed editor background added; existing functional grid is present, but reference tab/header, spacing and tactile hierarchy are not fully implemented. |
| Composition / Song | `SongEditor` and workspace | **Outstanding:** existing interaction, not yet matched to reference; requires native screenshots and state assessment. |
| Sound Design / Sound and Sample | `PadControlSurface`, workspace editor viewports | **Partial:** material background added; existing live controls and waveform require reference-aligned section treatment and actual workflow assessment. |
| Mixing / single bottom Mixer | `MixerStrip`, mixer viewport | **Partial:** strip painting; compact/expanded/collapsed layout and reference detail still need coverage and assessment. |
| Generator, Presets/Library, Inspector | `DrumsPages`, workspace dock pages | **Differing:** existing reachable live actions are retained; reference-aligned panels, focus and scrolling in every state remain to be verified. |
| Top chrome, focus/scale, 1040-wide view | `SuiteEditor`, `DrumsWorkspace`, shared `VoxLookAndFeel` | **Outstanding:** cohesive chrome, all widget states, native Windows host DPI and complete multi-view comparisons. Existing shared look and feel was not modified across other products. |

No DSP, MIDI serialization, parameter/FUID or audio callback changes are made for this paint work. Full reference coverage, exact-head Windows suite/validator, strict RT gate, factory content and the single final DAW/owner visual acceptance remain open. Do not describe this incremental pass as a completed redesign or release candidate.

First-pass local evidence: real production-editor offscreen captures [1040×700](evidence/hardware-first-pass/production-1040x700.png), [1600×1000](evidence/hardware-first-pass/production-1600x1000.png); previous [1040×700](evidence/product-acceptance/production-1040x700.png) and [1600×1000](evidence/product-acceptance/production-1600x1000.png) are the before views. Workspace-component captures at 1040×600 show [grid](evidence/hardware-first-pass/1040-editor-0-grid.png), [list](evidence/hardware-first-pass/1040-editor-0-list.png), [Song](evidence/hardware-first-pass/1040-editor-1-grid.png), [Sound](evidence/hardware-first-pass/1040-editor-2-grid.png), [Sample](evidence/hardware-first-pass/1040-editor-3-grid.png), [Generator](evidence/hardware-first-pass/native-generator-shortcut.png), and [Presets](evidence/hardware-first-pass/native-presets-shortcut.png). These are Linux JUCE offscreen component renders from the same source tree as this ledger, not Windows peer, VST3 host, OS DPI or owner-acceptance evidence. Mixing-specific and remaining full-editor state captures are still required.


## Workbench and hardware presentation checkpoint

The exact donor references are [#160 workbench e420d2c](evidence/approved-workbench/reference-160-1440x1000.png) and [#135 hardware 74513b1](evidence/approved-workbench/reference-135-1440x1050.png). These are screenshots of the supplied browser references, not product output. The native production JUCE editor captures from this same source tree are [1040x700](evidence/approved-workbench/production-1040x700.png), [1280x720](evidence/approved-workbench/production-1280x720.png), [1440x900](evidence/approved-workbench/production-1440x900.png), [1600x1000](evidence/approved-workbench/production-1600x1000.png), [Generator](evidence/approved-workbench/production-generator-1040x700.png) and [Presets](evidence/approved-workbench/production-presets-readiness-1040x700.png). Captures are Linux offscreen component renders, not Windows OS scaling, DAW evidence or owner approval.

The product-specific native painting adopts the workbench's graphite/amber button and header language, coloured Step lanes, metallic knobs, square-proportioned pads and eight-channel mixer viewport. The default left dock is wider for playable pads; saved layouts retain their stored widths. Drums-specific controls use the new presentation, while the base VOX look has no behavioural change for FX/Synth. Existing pad selection, MIDI export, host parameters, layout persistence and sound/RT code remain bound to the same functionality. The reference remains only partially matched: the workbench's complete transport/header hierarchy, Mixer detail and measured presentation, hardware-level pad captions, every Sound/Sample/Library state, side drag/drop preview and supported Windows DPI/DAW gates still require work. No visual acceptance is claimed.


The Pad Rack now includes separate SEL / M / S controls on every pad in both Grid and List. Mute and Solo are bound to the existing per-pad host parameters, with no new IDs; audition is still a separate face and selection does not audition. [1040x700 production editor](evidence/approved-workbench/rack-controls-1040x700.png) and [1040x600 workspace List](evidence/approved-workbench/rack-list-controls-1040x600.png) are Linux offscreen snapshots, not DAW acceptance.
