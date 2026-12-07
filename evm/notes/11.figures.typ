// Векторные схемы семинара 11.
#import "@preview/cetz:0.5.3": canvas, draw

#let mpi-figure(body, caption) = figure(
  body,
  caption: caption,
  kind: "sem11",
  supplement: [Рисунок],
  numbering: n => "11." + str(n),
)

#let diagram-text(x, y, body, size: 9pt) = draw.content((x, y), text(size: size, body))

#let diagram-box(x, y, width, height, body) = {
  draw.rect(
    (x - width / 2, y - height / 2),
    (x + width / 2, y + height / 2),
    stroke: .65pt,
    fill: luma(96%),
  )
  diagram-text(x, y, body)
}

#let diagram-arrow(..points) = draw.line(..points, stroke: .65pt, mark: (end: ">"))

#let exchange-diagram() = canvas({
  let left = 2
  let right = 12
  diagram-box(left, 4, 3.1, .7, [Процесс A])
  diagram-box(right, 4, 3.1, .7, [Процесс B])
  for x in (left, right) {
    diagram-arrow((x, 3.65), (x, .35))
  }
  diagram-arrow((left, 3.05), (right, 2.5))
  diagram-text(7, 3.16, [Данные от A к B])
  diagram-arrow((right, 1.9), (left, 1.35))
  diagram-text(7, 2, [Ответ от B к A])
  diagram-text(.7, .54, [Время], size: 8pt)
})

#let request-diagram() = canvas({
  diagram-box(1.9, 2.6, 3.8, .9, [Запустить обмен])
  diagram-box(6.9, 2.6, 4.6, .9, [Выполнить вычисления])
  diagram-box(12, 2.6, 4, .9, [Проверить запрос])
  diagram-box(12, .45, 4, .8, [Использовать результат])
  diagram-arrow((3.8, 2.6), (4.6, 2.6))
  diagram-arrow((9.2, 2.6), (10, 2.6))
  diagram-arrow((12, 2.15), (12, .85))
  diagram-text(13.15, 1.45, [Готово], size: 8.5pt)
  diagram-arrow((10.6, 2.15), (10.6, 1.35), (6.9, 1.35), (6.9, 2.15))
  diagram-text(8.85, 1, [Обмен ещё идёт], size: 8.5pt)
})
