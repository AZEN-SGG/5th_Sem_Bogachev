// Векторные схемы семинара 9. Все элементы создаёт CeTZ, растровых ресурсов нет.
#import "@preview/cetz:0.5.3": canvas, draw

#let label-at(x, y, body, size: 9pt) = draw.content((x, y), text(size: size, body))
#let panel(x, y, w, h, body, shade: 97%) = {
  draw.rect((x - w / 2, y - h / 2), (x + w / 2, y + h / 2),
    fill: luma(shade), stroke: 0.65pt)
  label-at(x, y, body)
}
#let edge(a, b, arrow: false, dashed: false, thick: false) = draw.line(a, b,
  stroke: (paint: black, thickness: if thick { 1.25pt } else { 0.65pt },
    dash: if dashed { "dashed" } else { "solid" }),
  mark: if arrow { (end: ">") } else { none })
#let fig9(body, caption) = figure(body, caption: caption, kind: "sem9",
  supplement: [Рисунок], numbering: n => "9." + str(n))

#let matrix-diagram() = canvas({
  // Циклическая смена полос B; номера внутри блоков обозначают потоки.
  let shades = (76%, 87%, 96%)
  for (x, title) in ((3.2, [Результат $C$]), (7.2, [Блоки $A$]), (11.2, [Полосы $B$])) {
    label-at(x, 9.45, title, size: 10pt)
  }
  for step in range(3) {
    let top = 8.8 - step * 3.0
    label-at(.65, top - 1.2, [Этап #(step + 1)], size: 9pt)
    label-at(5.2, top - 1.2, [+=], size: 16pt)
    label-at(9.2, top - 1.2, [$times$], size: 16pt)
    for r in range(3) {
      // Своя полоса результата у каждого потока.
      draw.rect((2, top - (r + 1) * .8), (4.4, top - r * .8),
        fill: luma(shades.at(r)), stroke: .6pt)
      label-at(3.2, top - (r + .5) * .8, [#(r + 1)])
      for c in range(3) {
        let active = c == calc.rem(r + step, 3)
        draw.rect((6 + c * .8, top - (r + 1) * .8),
          (6 + (c + 1) * .8, top - r * .8),
          fill: if active { luma(shades.at(r)) } else { white }, stroke: .5pt)
        if active { label-at(6 + (c + .5) * .8, top - (r + .5) * .8, [#(r + 1)]) }
      }
      let owner = calc.rem(r + 3 - step, 3)
      draw.rect((10, top - (r + 1) * .8), (12.4, top - r * .8),
        fill: luma(shades.at(owner)), stroke: .6pt)
      label-at(11.2, top - (r + .5) * .8, [#(owner + 1)])
    }
  }
})

#let cache-diagram() = canvas({
  panel(2.5, 2.0, 4.3, .8, [Ядро 0: изменяет $x$])
  panel(10.5, 2.0, 4.3, .8, [Ядро 1: изменяет $y$])
  edge((2.5, 1.6), (5.1, .45), arrow: true)
  edge((10.5, 1.6), (7.7, .45), arrow: true)
  for i in range(8) {
    panel(3.0 + i, 0, 1, .75,
      if i == 2 { [$x$] } else if i == 4 { [$y$] } else { [·] },
      shade: if i == 2 or i == 4 { 80% } else { 97% })
  }
  label-at(6.5, -.8, [Одна строка кэша: например, 64 байта = 8 значений double])
  label-at(6.5, -1.4, [Разные переменные, но общая единица когерентности])
})

#let raid-diagram() = canvas({
  for d in range(4) {
    label-at(1.5 + 3.4 * d, 3.3, [Диск #d], size: 10pt)
    for s in range(3) {
      let parity = d == 3 - s
      panel(1.5 + 3.4 * d, 2.5 - s * .85, 2.8, .65,
        if parity { [Паритет $P_#s$] } else { [Данные] },
        shade: if parity { 80% } else { 97% })
    }
  }
  label-at(6.6, -.25, [RAID 5: блоки паритета распределены по всем дискам массива])
  panel(6.6, -1.4, 6.8, .65, [RAID 0: чередование между группами])
  edge((5.3, -1.75), (3.0, -2.6))
  edge((7.9, -1.75), (10.2, -2.6))
  panel(3, -2.9, 4.8, .65, [Группа RAID 5: $k$ дисков])
  panel(10.2, -2.9, 4.8, .65, [Группа RAID 5: $k$ дисков])
  label-at(6.6, -3.8, [RAID 50; для RAID 60 группы заменяются на RAID 6])
})

#let gpu-diagram() = canvas({
  draw.rect((.1, -.4), (14.6, 4.9), stroke: .8pt)
  label-at(7.35, 4.55, [GPU: множество SM и общая память устройства], size: 10pt)
  for i in range(3) {
    let x = 2.65 + 4.55 * i
    panel(x, 2.7, 4.0, 2.5, [])
    label-at(x, 3.55, [SM #i], size: 10pt)
    label-at(x, 2.9, [Планировщики warp])
    label-at(x, 2.3, [Арифметические блоки])
    label-at(x, 1.7, [Регистры; shared memory])
    edge((x, 1.45), (x, .7))
  }
  panel(7.2, .35, 13.1, .7, [L2-кэш и контроллеры памяти])
  edge((7.2, -.4), (7.2, -1.0), thick: true)
  panel(7.2, -1.45, 10.3, .9, [Память GPU: HBM или GDDR; собственные каналы])
  edge((7.2, -1.9), (7.2, -2.65))
  panel(7.2, -3.05, 5.3, .8, [CPU и RAM хоста])
  label-at(11.4, -2.3, [PCIe / иной интерконнект])
})

#let cluster-diagram() = canvas({
  for i in range(2) {
    let x = 7.7 * i
    draw.rect((x, .6), (x + 7.0, 5.0), stroke: .8pt)
    label-at(x + 3.5, 4.65, [Вычислительный узел #i], size: 10pt)
    panel(x + 1.8, 3.8, 2.8, .7, [RAM 0])
    panel(x + 5.2, 3.8, 2.8, .7, [RAM 1])
    edge((x + 1.8, 3.45), (x + 1.8, 2.95), thick: true)
    edge((x + 5.2, 3.45), (x + 5.2, 2.95), thick: true)
    panel(x + 1.8, 2.4, 2.8, 1.1, [Сокет 0\ ядра, кэш, КП])
    panel(x + 5.2, 2.4, 2.8, 1.1, [Сокет 1\ ядра, кэш, КП])
    edge((x + 3.2, 2.4), (x + 3.8, 2.4), thick: true)
    edge((x + 1.8, 1.85), (x + 3.5, 1.35))
    panel(x + 3.5, 1.0, 3.5, .65, [Адаптер NIC / HCA])
    edge((x + 3.5, .6), (x + 3.5, -.4))
  }
  panel(7.35, -.8, 13.0, .8, [Коммуникационная сеть кластера: Ethernet или InfiniBand])
  label-at(7.35, -1.7, [КП = контроллер памяти. Внутри узла: ccNUMA; между узлами: обмен сообщениями.])
})

#let rdma-diagram() = canvas({
  for (x, title) in ((2.4, [Узел A]), (11.6, [Узел B])) {
    label-at(x, 3.0, title, size: 10pt)
    panel(x, 2.0, 4.3, 1.1, [Зарегистрированный\ буфер приложения в RAM])
    panel(x, .0, 3.2, .8, [Адаптер RDMA])
  }
  edge((2.4, 1.45), (2.4, .4), arrow: true, thick: true)
  edge((4, 0), (10, 0), arrow: true, thick: true)
  edge((11.6, .4), (11.6, 1.45), arrow: true, thick: true)
  label-at(7, .5, [InfiniBand / RoCE])
  label-at(7, -.65, [Данные RDMA Write])
  label-at(7, -1.45, [CPU готовит операцию и проверяет завершение; перенос выполняют адаптеры])
})

#let torus-diagram() = canvas({
  let sx = 1.5
  let sy = .9
  for y in range(6) {
    for x in range(7) { edge((x * sx, y * sy), ((x + 1) * sx, y * sy)) }
    let outer = -.6 - y * .22
    draw.line((0, y * sy), (-.45 - y * .19, y * sy),
      (-.45 - y * .19, outer), (11.0 + y * .19, outer),
      (11.0 + y * .19, y * sy), (10.5, y * sy),
      stroke: (paint: luma(45%), thickness: .45pt, dash: "dashed"))
  }
  for x in range(8) {
    for y in range(5) { edge((x * sx, y * sy), (x * sx, (y + 1) * sy)) }
    // Вертикальные замыкания показаны парными метками вместо восьми длинных дуг.
    edge((x * sx, -.22), (x * sx, -.42), dashed: true)
    edge((x * sx, 4.72), (x * sx, 5.05), dashed: true)
    label-at(x * sx, 5.35, [v#x], size: 8pt)
    label-at(x * sx, -2.05, [v#x], size: 8pt)
  }
  // Короткий маршрут из (0,0) в (7,5) через два замыкания.
  for y in range(6) {
    for x in range(8) {
      panel(x * sx, y * sy, .66, .4, [#x,#y],
        shade: if (x == 0 and y == 0) or (x == 7 and y == 5) { 76% } else { 100% })
    }
  }
  label-at(5.25, 6.05, [8 столбцов × 6 строк = 48 узлов; у каждого 4 соседа], size: 10pt)
})

#let mesh-diagram() = canvas({
  let pts = ((3, 3), (11, 3), (3, 0), (11, 0))
  for i in range(4) {
    for j in range(i + 1, 4) {
      let a = pts.at(i)
      let b = pts.at(j)
      let dx = b.at(0) - a.at(0); let dy = b.at(1) - a.at(1); let len = calc.sqrt(dx * dx + dy * dy); let ox = -.09 * dy / len; let oy = .09 * dx / len
      edge((a.at(0) - ox, a.at(1) - oy), (b.at(0) - ox, b.at(1) - oy))
      edge((a.at(0) + ox, a.at(1) + oy), (b.at(0) + ox, b.at(1) + oy))
    }
  }
  for (i, pt) in pts.enumerate() {
    panel(pt.at(0), pt.at(1), 3.1, 1.1, [Коммутатор #i\ 36 портов])
    label-at(pt.at(0), pt.at(1) + if i < 2 { 1.0 } else { -1.0 }, [30 портов к узлам])
  }
  label-at(7, -1.8, [Каждая пара коммутаторов: 2 линии; каждый коммутатор: 6 межкоммутаторных портов])
})

#let tree-diagram() = canvas({
  label-at(3.0, 4.3, [Обычное дерево], size: 10pt)
  for x in (1.1, 4.9) { edge((3, 3.3), (x, 1.8)) }
  for (x, a, b) in ((1.1, .3, 1.9), (4.9, 4.1, 5.7)) {
    edge((x, 1.8), (a, 0))
    edge((x, 1.8), (b, 0))
    panel(x, 1.8, 2.2, .6, [Коммутатор])
  }
  panel(3, 3.3, 2.2, 1.0, [Верхний\ уровень])
  for x in (.3, 1.9, 4.1, 5.7) { panel(x, 0, 1.15, .6, [Узел]) }
  label-at(3, -.9, [Один путь; верхние линии делят потоки])
  label-at(11.15, 4.3, [Двухуровневая Clos-сеть], size: 10pt)
  for top in (9.3, 13.0) {
    for bottom in (9.3, 13.0) { edge((top, 3.3), (bottom, 1.8)) }
  }
  for x in (9.3, 13.0) {
    panel(x, 3.3, 2.2, .65, [Spine])
    panel(x, 1.8, 2.2, .65, [Leaf])
    edge((x, 1.5), (x - .7, .3))
    edge((x, 1.5), (x + .7, .3))
    panel(x - .7, 0, 1.15, .6, [Узел])
    panel(x + .7, 0, 1.15, .6, [Узел])
  }
  label-at(11.15, -.9, [Несколько путей; ёмкость uplink выбирают])
})

#let broadcast-diagram() = canvas({
  let dx = 1.65
  for r in range(8) { label-at(2.0 + r * dx, 3.7, [$P_#r$], size: 10pt) }
  for stage in range(4) {
    let y = 3.0 - stage * 1.1
    label-at(.2, y, if stage == 0 { [Старт] } else { [Шаг #stage] })
    for r in range(8) {
      draw.circle((2 + r * dx, y), radius: .19,
        fill: if r < calc.pow(2, stage) { luma(35%) } else { white }, stroke: .65pt)
    }
    if stage > 0 {
      let count = int(calc.pow(2, stage - 1))
      for r in range(count) {
        edge((2 + r * dx, y + .9), (2 + (r + count) * dx, y + .2), arrow: true)
      }
    }
  }
  label-at(7.7, -1.1, [Закрашенный узел уже имеет данные. На каждом шаге отправители работают параллельно.])
})
