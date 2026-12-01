# Native workbench geometry

Reference: approved workbench #160 at `e420d2c0fa95cebf4ec0ff0c4b359d9d35c28d93`, particularly `drums.css`, `layout.ts` and `design-system/system.css`. Dimensions are logical pixels; browser-global navigation is excluded.

| Reference | Native mapping |
| --- | --- |
| 22 outer margin, 12 work-area gutters, 264/224 default dock widths | `workspace::arrange` and `layout::factory`; saved dock widths still take precedence |
| Separate product actions and 47px transport surface | `SuiteEditor` opts Drums into its native product frame; `DrumsWorkspace` owns the product heading and actions, with a separate 46px transport surface |
| Framed dock panels and approximately 40px dock headers | `DrumsDockZone::Group`; dock tabs use the Drums-specific look and keyboard-focus treatment |
| 9px rack inset, 5px card gaps, 4 columns, face aspect 1.1, 17px commands | `DrumsWorkspace::resized` and `PadCell`; native command row 20px for targets |
| Pattern selection in Step toolbar; transport fallback when Step is hidden | `DrumsWorkspace::resized` reparents the same host-bound selector into `PatternEditor`; no new parameter or copied state |
| Step rows capped at 24px, 92px instrument column, 9px sheet inset and compact parameter lane | `PatternEditor::Grid` and `layoutGrid`; hit testing, ruler, cells and parameter lanes share the same musical time mapping |
| Step footer Locks mode and lane/step protection | `PatternEditor` writes the existing step lock and generator lane-lock state; both step and lane edits use the existing Undo history. The drawn lane targets are not yet individually exposed as accessibility controls. |
| Inspector identity, Level/Pan above Tune/Decay, route and primary Sound Editor action | `Inspector`; its original parameter attachments retain their identities, and values and meter data come from processor state |

This mapping is implementation guidance, not visual acceptance. Compare the production editor against the approved workbench at equivalent logical sizes and document unresolved differences before requesting review.

## Linux diagnostic (not a visual or host pass)

A production-editor-only smoke run under Xvfb on the message thread at this checkpoint returns zero explicit test failures but logs 702 JUCE `juce_Messaging_linux.cpp:87` assertions. The optional `VOX_TRACE_ASSERTIONS=1` diagnostic retains the assertions and captures the first stack: `DrumsProcessor::createEditor` → `DrumsWorkspace` → `PadControlSurface::Impl::context` → `AudioProcessorValueTreeState::SliderAttachment` → `Slider::setNormalisableRange` → `Value::ValueSource::sendChangeMessage` → `AsyncUpdater::triggerAsyncUpdate` → `InternalMessageQueue::postMessage`. JUCE's 128-notification socket threshold is reached during synchronous construction before the message loop resumes. This is a real message-queue saturation condition, not evidence that the audio callback failed, and also reproduces on base `9322581`; it remains unresolved.

The full GUI suite originally terminated with X11 `BadAtom` under bare Xvfb, also on the unmodified base. GDB traced the first invalid request to JUCE window creation with `WM_PROTOCOLS` absent; after creating the protocol atoms, another invalid request was traced to JUCE querying the absent `_NET_WM_STATE`. With a running Openbox window manager and its theme search path configured, the full Xvfb suite completed with zero explicit failures and no `BadAtom`. It still logged 22,493 message-queue assertions and three audio-format leak assertions at shutdown; a production-editor-only smoke did not report those leak assertions. A subsequent Openbox run with the bank-scroll and selection changes also reported zero explicit failures, 22,491 queue assertions and the same three shutdown leak assertions. Neither run constitutes a clean GUI qualification. The GDB sessions retained normal assertions while avoiding debugger traps, and local raw logs and decoded stacks were retained for investigation.

## Working comparison at 1440 × 900

An internal, unaccepted comparison used the real production editor and the pinned #160 workbench with its 58px browser suite bar removed. Both are at 1440 × 900 logical pixels, Beatmaking, pad 1 selected, transport stopped. The native panel bounds are x=22/width=264 for Rack, x=298/width=884 for the centre and x=1194/width=224 for Inspector. Their common top is y=152 versus y=148 in the reference; the mixer starts at y=702 versus y=700. Native Pattern/Song controls address the actual stored Song playback state, while the reference Play Preview and demo clock are not native host transport controls.

This is not an equivalent-content or acceptance comparison: #160 uses illustrative kit names and pattern data, whereas native reads its real kit and pattern. The Step toolbar and lane controls, meter and fader details, typography, pin presentation and mixer controls still differ; remaining modes and views require the same comparison. The X11 and message-queue diagnostics above also remain open. No owner acceptance has been requested.

The later production-editor smoke also captured normal, independently selected/pinned and actual dock-drag-preview states at 1440 × 900. With Openbox running, it and the full suite reported zero explicit failures; the latter still emitted 22,491 queue assertions and the same three shutdown audio-format leak assertions. This is diagnostic evidence, not visual acceptance or a clean test pass.
