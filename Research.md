# Research
[Статья про синхронизацию](https://spcomnav.uab.es/docs/conferences/Bartolucci_NAVITEC_2016.pdf)

SYNC_IN(PIN16) of P28 header slave board -> SYNC_CMD(PIN15) of P28 header main board.  

Одна из плат HackRF (main board, MB) может выступать как триггер для второй (slave board, SB), т. е.  
 - CLKIN -> CLKOUT для синхронизации по частоте.
 - SYNC_IN -> SYNC_CMD для синхронизации по времени. 


### Проверка синхронизации
1.
```
    hackrf_clock -d <SERIAL_MASTER> -o 1   - на MB
    hackrf-clock -d <SERIAL_SLAVE> -i      - на SB
```

2.
SB:
```
    hackrf_transfer -H -d <SERIAL_SLAVE> \
    -f 433000000 -s 2000000 -n 4000000 \
    -a 0 -l 32 -g 32 \
    -r rx_slave.cs8 
```

MB: 
```
    hackrf_transfer -d <SERIAL_MASTER> \
    -f 433000000 -s 2000000 -n 4000000 \
    -a 0 -l 32 -g 32 \
    -r rx_master.cs8
```

По документации: -H заставляет ждать триггер; второй hackrf_transfer никаких спец-опций для trigger out не требует; старт будет синхронен точнее одного периода дискретизации.  
`.cs8` - complex signed 8-bit - комплексные IQ семплы.
```c
    I[n] = (int8_t) b[2*n]
    Q[n] = (int8_t) b[2*n + 1]
```
т. е. чередование I, Q, I, Q

### Тестовые запуски
 - Источник - $ 433 MHz  => d \le \lambda / 2 => d = 0,35 м $ 
 - 10 MHZ sync: CLKOUT of rev9 board -> CLKIN of <rev6 board.
 - Hardware triggering: MB PIN15 -> SB PIN16, [source](https://hackrf.readthedocs.io/en/latest/hardware_triggering.html)

Из [документации](https://hackrf.readthedocs.io/en/latest/synchronization_checklist.html):
```
A single HackRF One at 20 MHz sample rate uses practically all the bandwidth of a single USB 2.0 bus. Unless using very low sample rates, each HackRF should be connected to its own bus.
```
т. е. каждый HackRF должен быть подключен к отдельным usb-контроллерам (???)  
<u>Не писать на медленный диск</u>, т. к. возможны потери семплов, авторы статьи использовали ramfs ([tmpfs docs 1](https://www.kernel.org/doc/Documentation/filesystems/tmpfs.txt), [tmpfs docs2](https://man7.org/linux/man-pages/man5/tmpfs.5.html))

### TODO
1. Найти $\varphi_0$ - постоянный фазовый сдвиг всей системы, который нужно будет вычитать при рассчетах  
Самый простой способ калибровки:
    - Передатчик в середине базы $d$ (перпендикулярно линии между антеннами, расстояние 2-3 метра)
    - Записать синхронный захват
    - По записанным IQ посчитать:  $r = \frac{1}{M} \sum y_1 \left[n\right] y_2^* \left[n\right]$ на окне 10-50 мс
2. Код для получения raw IQ семлов, посчитать п.1 в оффлайне
