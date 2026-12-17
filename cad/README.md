# Suspension chassis study

![Illustrative reconstruction from the parametric model](../docs/chassis.jpg)

This is a new packaging study for a four-wheel suspension chassis. The model uses representative motors, upright links, springs, radio and driver envelopes. It illustrates routing and placement. Spring rates, axle clearances, mass distribution and load capacity are unknown.

| Part | File | Nominal size | Quantity |
| --- | --- | --- | --- |
| Slotted electronics deck | [deck.stl](deck.stl) | 186 × 112 × 3.6 mm | 1 |
| Cross strap | [strap.stl](strap.stl) | 98 × 12 × 3 mm | 2 |

The [OpenSCAD file](car.scad) uses millimetres. The default assembly shows a 136 mm wheelbase, 166 mm track and 76 mm tyres. These are proposed dimensions. Only the deck and strap are separate print candidates. The render is a CAD illustration, and the short leads indicate routing only. Use the [wiring drawing](../hardware/wiring.svg) for electrical connections.

## Fit before printing

Measure frame rail spacing, full wheel travel, motor clearance and the actual mounting holes. Edit the slot positions and the corresponding support geometry together. The deck uses 3.5 mm nominal mounting slots and 4 mm tie slots. Check fastener head clearance on a small sample first. Mount electronics on insulated standoffs or suitable carriers, keeping solder joints away from the frame. Add independent pack restraint and leave access to the power disconnect.

```sh
openscad -D 'part="deck"' -o deck.stl car.scad
openscad -D 'part="strap"' -o strap.stl car.scad
```

Print both flat at 100% scale. A 0.20 mm layer and four walls are starting values for a fit check. With wheels unloaded, cycle each corner through the full suspension travel. Reject any fit that pinches cables or lets a tyre contact the deck. Both supplied meshes passed a closed-volume check. No physical fit or strength test has been recorded.
