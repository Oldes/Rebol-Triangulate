![rebol-triangulator](https://github.com/user-attachments/assets/718e7a19-eaf5-4c1a-9a35-7b787c199833)

[![Rebol-Triangulate CI](https://github.com/Siskin-framework/Rebol-Triangulate/actions/workflows/main.yml/badge.svg)](https://github.com/Siskin-framework/Rebol-Triangulate/actions/workflows/main.yml)
[![Gitter](https://badges.gitter.im/rebol3/community.svg)](https://app.gitter.im/#/room/#Rebol3:gitter.im)

# Rebol/Triangulate

[Triangle](https://www.cs.cmu.edu/~quake/triangle.html) (A Two-Dimensional Quality Mesh Generator and Delaunay Triangulator) extension for [Rebol3](https://github.com/Siskin-framework/Rebol)

# Basic usage example

```rebol
import 'triangulate

;- the `inp` object must have at least `points` as a vector with decimal values
inp: object [
   points: #(f64! [
       0.0   0.0
       10.0  0.0
       10.0  10.0
       0.0   10.0
       2.5   2.5
   ])
   report: true ;; will print triangulation info
]

out: object [
	points:          none
	attributes:      none
	markers:         none
	segments:        none
	segment-markers: none
	edges:           none
	triangles:       none

	; voronoi output:
	v-points:        none
	v-attributes:    none
	v-edges:         none
	v-norms:         none
]

triangulate inp out ;; the triangulation request

;- the `out` object should now contain the result of the triangulation

? out
```
Should output:
```
Initial triangulation:

Point    0:  0  0   marker 1
Point    1:  10  0   marker 1
Point    2:  10  10   marker 1
Point    3:  0  10   marker 1
Point    4:  2.5  2.5   marker 0

Segment    0 points:     1     0   marker 1
Segment    1 points:     2     1   marker 1
Segment    2 points:     3     2   marker 1
Segment    3 points:     0     3   marker 1

Edge    0 points:     3     0   marker 1
Edge    1 points:     0     4   marker 0
Edge    2 points:     4     3   marker 0
Edge    3 points:     4     1   marker 0
Edge    4 points:     1     2   marker 1
Edge    5 points:     2     4   marker 0
Edge    6 points:     0     1   marker 1
Edge    7 points:     2     3   marker 1

Initial Voronoi diagram:

Point    0:  -2.5  5
Point    1:  7.5  5
Point    2:  5  -2.5
Point    3:  5  7.5

Edge    0 points:     0    -1  -10  0
Edge    1 points:     0     2
Edge    2 points:     0     3
Edge    3 points:     1     2
Edge    4 points:     1    -1  10  0
Edge    5 points:     1     3
Edge    6 points:     2    -1  0  -10
Edge    7 points:     3    -1  0  10

OUT is an object of value:
  points            vector!    length: 10 #(float64! [0.0 0.0 10.0 0.0 1...
  attributes        none!      none
  markers           vector!    length: 5 #(int32! [1 1 1 1 0])
  segments          vector!    length: 8 #(int32! [1 0 2 1 3 2 0 3])
  segment-markers   vector!    length: 4 #(int32! [1 1 1 1])
  edges             vector!    length: 16 #(int32! [3 0 0 4 4 3 4 1 1 2 ...
  triangles         vector!    length: 12 #(int32! [3 0 4 4 1 2 1 4 0 4 ...
  v-points          vector!    length: 8 #(float64! [-2.5 5.0 7.5 5.0 5....
  v-attributes      none!      none
  v-edges           vector!    length: 16 #(int32! [0 -1 0 2 0 3 1 2 1 -...
  v-norms           vector!    length: 16 #(float64! [-10.0 0.0 0.0 0.0 ...
```

`triangles` holds the corner indices of the four triangles, three per triangle -
here every edge of the square together with the point in the middle.

`v-norms` has two values per Voronoi edge. Only the rays - the edges whose
second point is `-1` - carry a direction; the norms of the finite edges are zero.

## Input fields

Only `points` is required. Every other field may be missing or `none`.

```rebol
;Field       Type          Description
points       #(f64!)       "Pairs of X/Y coordinates; at least three points"
attributes   #(f64!)       "Attributes carried by the points; the same count for each of them"
markers      #(i32!)       "One boundary marker per point"
regions      #(f64!)       "Regions, four numbers each: X, Y, attribute and area constraint"
report       logic!        "Prints the triangulation and the Voronoi diagram"
```

## Output fields

The result object is filled in place and only where it already has a field, so
declaring just the parts which are of interest is enough:

```rebol
out: object [edges: none] ;; we are interested only in the edges
```

# Delaunay triangulation of a set of vertices
```rebol
import 'triangulate
import 'blend2d

inp: object [
   ; spiral shaped input points
   points: #(f64! [
      390.0 390.0
      327.6 526.4
      187.5 455.4
      144.0 307.7
      193.5 163.5
      310.2  64.5
      458.1  28.5
      607.5  58.5
      733.5 141.0
      822.0 264.3
      864.0 409.7
      858.0 561.0
      805.5 702.0
      714.0 823.5
      594.0 913.5
   ])
   report: true
]

out: object [
	edges: none ; we are interested only in the edges
]

triangulate inp out

img: draw 1024x1024 [

   ; draw edges...
   line-width 2
   pen blue   line  :inp/points :out/edges

   ; draw input points
   line-width 0
   point-size 10
   fill red   point :inp/points
]

save %out/spiral.png img
```
Results to:
<img src="test/out/spiral.png">

# Real life example

More advanced example is [triangulate-image.r3](test/triangulate-image.r3), which is using the triangulation
to draw line effects like:
<img src="test/out/Vermeer.jpg">

or:
<img src="test/out/Spiral_Tribe.jpg">

# Building

The extension is built with the [Siskin builder](https://github.com/Siskin-framework/Builder):

```
siskin Rebol-Triangulate.nest
```

`%src/gen-triangulate.h` and `%src/gen-triangulate.c` - the command table, the
word enums and the module's header - are generated from the declarative
specification in `%src/triangulate.reb` by `%make-extension.r3`, which the nest
file runs before the compilation.

The same run (with `--readme`) refreshes the command reference below from the
very same specification - everything from the `## Extension commands:` heading
on is regenerated at each build and should not be edited by hand.

## Extension commands:


#### `triangulate` `:in` `:out`
Triangulates a set of points; the results are stored in the output object
* `in` `[object!]` Must have `points` as a 64bit decimal vector; see the README for the optional fields
* `out` `[object!]` Only the fields which this object already has are filled in
