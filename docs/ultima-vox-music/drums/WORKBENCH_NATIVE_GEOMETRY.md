# Native workbench geometry

Reference: approved workbench #160 at `e420d2c0fa95cebf4ec0ff0c4b359d9d35c28d93`, particularly `drums.css`, `layout.ts` and `design-system/system.css`. Dimensions are logical pixels; browser-global navigation is excluded.

| Reference | Native mapping |
| --- | --- |
| 22 outer margin, 12 work-area gutters, 264/224 default dock widths | `workspace::arrange` and `layout::factory`; saved dock widths still take precedence |
| Separate product actions and 47px transport surface | `SuiteEditor` product frame and `DrumsWorkspace` actions/transport; native transport height currently 36px |
| 9px rack inset, 5px card gaps, 4 columns, face aspect 1.1, 17px commands | `DrumsWorkspace::resized` and `PadCell`; native command row 20px for targets |
| Step rows capped at 24px | `PatternEditor::Grid::gridHeight`; hit testing and rendering share this mapping |
| Inspector identity, Quick Controls, route and action | `Inspector`; values and meter data come from processor state |

This mapping is implementation guidance, not visual acceptance. Compare the production editor against the approved workbench at equivalent logical sizes and document unresolved differences before requesting review.
