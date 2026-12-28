# PCB design

A schematic captures connectivity; PCB layout implements it through footprints, routing and planes. ERC checks electrical rules; DRC checks layout rules. Passing these checks does not prove component ratings, thermal behavior, isolation or product safety. Verify datasheet pinout, pad geometry, polarity, return paths, test points and manufacturing data.

Project examples: U21 replacement footprint compatibility and converter marking remain distinct questions; 470 Ω vs 1 kΩ output resistor discrepancy needs actual inspection. See [inventory](../products/standalone/development/electrical_components_and_purpose.md) and [KiCad sources](../../hardware/kicad/swexai_ctrl/).
