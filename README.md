# 🧻 Paper Folder
![Demonstration](test-scripts/screenshots/to-svg.svg)<br>
Paper folder provides a way to work with FOLD (Flexible Origami List Datastructure).<br>
Draw crease patterns and simulate them, freeze the intermediate results as key frames.<br>
Export precomputed folding animation as an easy to parse series of meshes.<br>

## Motivation
My research curiosity here is to classify locally flat-foldable crease graphs,<br>
with the condition that their dual graphs also retain interior flat-foldability.<br>
One example is a [hyperbolic paraboloid origami](https://github.com/ELF32bit/origami-hyperbolic-paraboloid) without a central square.

> Such crease patterns satisfy [Maekawa's](https://en.wikipedia.org/wiki/Maekawa%27s_theorem) and [Kawasaki's](https://en.wikipedia.org/wiki/Kawasaki%27s_theorem) theorems.<br>
Try proving that a triangle **dual** can never satisfy |M - V| = 2 condition.

## Current features
* FOLD specification (version 1.2) validation.
* Convert from and to FOLD, JSON, SVG, OBJ files.
* Abstract graphs support with advanced coloring.
* Generate locally flat-foldable SVG crease patterns.

## Upcoming features
State | Module | Commentary
-- | ---------------------- | ----------------------------------------------------------- |
✅ | argparse               | Needs parsing extensions.<br>
🟨 | collections            | Set and Map are unordered.<br>
✅ | commands               | CLI commands (more incoming).<br>
✅ | definitions            | Modern, Rust-like syntax sugar.<br>
❌ | fold_deserialization   | No support for SVG triangulation yet.<br>Math module needs BVH2 and Bezier2.<br>
✅ | fold_generation        | Desperate for clever math optimizations.<br>Set Kawasaki error very high to see results!<br>
❌ | fold_graph             | Work in progress! Basic methods only.<br>`fold_graph_VV_from_FV` see 2D example.<br>`fold_graph_VF_from_VV` convoluted walk.<br>`fold_graph_EF_from_FV` nasty projection.<br>`fold_graph_FV_*` family not complete.<br>
✅ | fold_serialization     | SVG can support more display modes.<br>SVG does not respect `faceOrders` array.<br>
❌ | fold_simulation        | Considering a different approach.<br>More research is necessary.<br>
✅ | fold_specification     | Is extended with common mesh arrays.<br>`vertices_paint` 32-bit vertices colors.<br>`faces_material` supporting HTML colors.<br>`uvs_coords`, `uv2s_coords` for texturing.<br>`normals_coords` for 3D shading.<br>
✅ | fold_validation        | Hashing can fail for generatable arrays.<br>`edgeOrders` can contain circular references.<br>`faceOrders` can contain circular references.<br>
🟨 | math                   | Needs full BVH2, BVH3 accelerators.<br>Triangle/Polygon helpers would be nice.<br>

## Building the project
Run the command inside a terminal.<br>
```Bash
make && \
./paper-folder validate \
"assets/rabbit-ear/kissing-squares.fold"
```
```Go
⛔INVALID: "assets/rabbit-ear/kissing-squares.fold"
⚠️frame:0: faces_vertices and faces_edges mismatching winding
⚠️frame:0: faces_vertices and faces_faces mismatching winding
⚠️frame:0: faces_edges and faces_faces mismatching winding
```

## Chaining multiple commands
```Bash
./paper-folder clear -f 0 --FE --FF \
"assets/rabbit-ear/kissing-squares.fold" | \
./paper-folder validate
```
```Go
✅VALID: "STDIN"
```
