// Векторные схемы семинара 5.
#import "@preview/cetz:0.5.3": canvas, draw

#let txt5(x, y, body, size: 9pt) = draw.content((x,y), text(size:size,body))
#let box5(x,y,w,h,body,shade:97%) = {
  draw.rect((x - w/2,y - h/2),(x+w/2,y+h/2),fill:luma(shade),stroke:.65pt)
  txt5(x,y,body)
}
#let arrow5(..points) = draw.line(..points,stroke:.65pt,mark:(end:">"))
#let fig5(body,caption) = figure(body,caption:caption,kind:"sem5",supplement:[Рисунок],numbering:n=>"5."+str(n))

#let process5() = canvas({
  draw.rect((0,0),(14.8,5.5),stroke:.8pt)
  txt5(7.4,5.1,[Один процесс: общее адресное пространство],size:10pt)
  box5(7.4,4.1,13.5,.9,[Общие код, глобальные переменные, куча и открытые файлы],shade:91%)
  for (x,n) in ((3.7,1),(11.1,2)) {
    draw.rect((x - 3.1,.4),(x+3.1,3.2),stroke:.65pt)
    txt5(x,2.8,[Поток #n],size:10pt)
    txt5(x,2.1,[Своя позиция в программе и регистры])
    box5(x,1.05,5.3,.8,[Свой стек вызовов],shade:100%)
    arrow5((x,3.2),(x,3.65))
  }
})

#let states5() = canvas({
  box5(3.5,2.2,3,.9,[Готов])
  box5(10.5,2.2,3,.9,[Выполняется],shade:86%)
  box5(7,-.7,3.3,.9,[Ожидает])
  box5(14.0,2.2,2.6,.9,[Завершён])
  arrow5((5,2.2),(9,2.2))
  txt5(7,2.65,[Получил CPU])
  arrow5((10.5,2.65),(10.5,4),(3.5,4),(3.5,2.65))
  txt5(7,4.4,[Вытеснен: снова ждёт CPU])
  arrow5((9.6,1.75),(8.1,-.25))
  txt5(10.8,.45,[Нужно событие])
  arrow5((5.9,-.25),(4.4,1.75))
  txt5(3.0,.45,[Событие произошло])
  arrow5((12,2.2),(12.7,2.2))
  txt5(12.4,2.95,[Выход],size:8pt)
})

#let scheduling5() = canvas({
  let names=([A],[B],[C])
  let shades=(77%,88%,98%)
  let left=2.4
  let width=1.8
  txt5(7.2,4.6,[Один CPU: потоки чередуются],size:10pt)
  txt5(.9,3.6,[CPU 0])
  for i in range(6) {
    let n=calc.rem(i,3)
    box5(left+(i+.5)*width,3.6,width,.8,names.at(n),shade:shades.at(n))
  }
  txt5(7.2,2.5,[Два CPU: два потока работают одновременно],size:10pt)
  for (y,title,order) in ((1.5,[CPU 0],(0,2,1)),(.3,[CPU 1],(1,0,2))) {
    txt5(.9,y,title)
    for (i,n) in order.enumerate() {
      box5(left+(i+.5)*width,y,width,.8,names.at(n),shade:shades.at(n))
    }
  }
  txt5(10.8,.9,[Та же работа закончена\ за три кванта])
  txt5(7.2,-.65,[Каждый прямоугольник - один квант времени])
})

#let shared5() = canvas({
  for (x,title,base) in ((3.2,[Процесс A],[0x4000]),(11.6,[Процесс B],[0x9000])) {
    draw.rect((x - 2.8,2.4),(x+2.8,5.1),stroke:.7pt)
    txt5(x,4.7,title,size:10pt)
    txt5(x,4.0,[Своё адресное пространство])
    box5(x,3.1,4.7,.8,[Начало сегмента: #base],shade:91%)
  }
  box5(7.4,.55,7.5,1.6,[Общий сегмент\ одни и те же физические данные],shade:86%)
  arrow5((3.2,2.4),(6.1,1.35))
  arrow5((11.6,2.4),(8.7,1.35))
  txt5(7.4,-.85,[Объект на смещении 16: адрес A = 0x4010, адрес B = 0x9010])
})

#let semaphore5() = canvas({
  for (x,title,state,users,queue) in (
    (2.4,[Ресурсы свободны],[$S=2$],[Два свободных места],[Очередь пуста]),
    (7.4,[A и B получили доступ],[$S=0$],[Ресурс 1: A\ Ресурс 2: B],[C ожидает]),
    (12.4,[B уступил место C],[$S=0$],[Ресурс 1: A\ Ресурс 2: C],[C продолжает работу])
  ) {
    draw.rect((x - 2.25,0),(x+2.25,4.0),stroke:.65pt)
    txt5(x,3.55,title,size:9pt)
    txt5(x,2.85,state,size:11pt)
    box5(x,1.65,3.9,1.2,users,shade:91%)
    txt5(x,.45,queue,size:8.5pt)
  }
  arrow5((4.65,1.65),(5.15,1.65))
  arrow5((9.65,1.65),(10.15,1.65))
})
