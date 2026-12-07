// Векторные схемы семинара 12.
#import "@preview/cetz:0.5.3": canvas, draw

#let mpi-figure(body, caption) = figure(
  body,
  caption: caption,
  kind: "sem12",
  supplement: [Рисунок],
  numbering: n => "12." + str(n),
)

#let label(x, y, body, size: 9pt) = draw.content((x, y), text(size: size, body))

#let box(x, y, w, h, body, fill: luma(96%)) = {
  draw.rect(
    (x - w / 2, y - h / 2), (x + w / 2, y + h / 2),
    stroke: .6pt, fill: fill,
  )
  label(x, y, body)
}

#let arrow(..points) = draw.line(..points, stroke: .65pt, mark: (end: ">"))

#let reduction-diagram() = canvas({
  for (i, value) in ("2, 7", "5, 1", "4, 6").enumerate() {
    let x = 2.25 + 4 * i
    label(x, 2.72, [Ранг #i])
    box(x, 2.03, 2.55, .65, [#value])
    arrow((x, 1.705), (x, 1.22), (5.55 + .7 * i, .72))
  }
  box(6.25, .35, 3.75, .74, [Ранг 0 · 5, 7], fill: luma(91%))
  label(9.95, .35, [#raw("MPI_MAX")])
})

#let gather-scatter-diagram() = canvas({
  for (center, title) in ((3.6, "MPI_Gather"), (11.6, "MPI_Scatter")) {
    label(center, 2.8, raw(title))
    let gather = title == "MPI_Gather"
    let root-y = if gather { .42 } else { 2.01 }
    let rank-y = if gather { 2.01 } else { .42 }
    label(center - 3.02, root-y, [Ранг 0], size: 8.5pt)
    for (i, value) in ("10, 11", "20, 21", "30, 31").enumerate() {
      let x = center + (i - 1) * 2.15
      let slot = center + (i - 1) * 1.48
      box(slot, root-y, 1.48, .64, [#value], fill: luma(91%))
      box(x, rank-y, 1.52, .64, [#value])
      label(x, if gather { 2.52 } else { -.12 }, [Ранг #i], size: 8.5pt)
      if gather {
        arrow((x, rank-y - .32), (slot, root-y + .32))
      } else {
        arrow((slot, root-y - .32), (x, rank-y + .32))
      }
    }
  }
})

#let memory-diagram() = canvas({
  let unit = .315
  let x0 = 1.65
  for (y, name, parts) in (
    (2.02, "A", ((0, 4, "n"), (4, 20, "s[20]"), (24, 8, "v"))),
    (.65, "B", ((0, 4, "n"), (4, 4, "·"), (8, 8, "v"), (16, 20, "s[20]"), (36, 4, "·"))),
  ) {
    label(.9, y, raw(name), size: 10pt)
    for (offset, length, name) in parts {
      let x = x0 + offset * unit
      box(
        x + length * unit / 2, y, length * unit, .68,
        raw(name), fill: if name == "·" { luma(84%) } else { luma(97%) },
      )
      label(x, y - .58, [#offset], size: 8pt)
    }
    let total = if name == "A" { 32 } else { 40 }
    label(x0 + total * unit, y - .58, [#total], size: 8pt)
  }
})
