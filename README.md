# EcoLab4 — система друзей Фибоначчи

Вариант 15. Компонент `Eco.MemoryManager1Lab` выделяет память блоками размером 1, 2, 3, 5, 8, 13… квантов по 32 байта. Клиент запускается на bare metal в QEMU для Raspberry Pi 3B и выводит результаты через Eco.VFB1.

## Запуск на macOS

Из корня проекта запустите готовый образ:

```sh
./run.sh
```

После изменения исходников соберите библиотеку, затем ядро и запустите QEMU из корня проекта.

```sh
make -C Eco.MemoryManager1Lab/AssemblyFiles/EcoOS/aarch64_gcc_13_2_1 && \
make -C MySimpleEcoOS/AssemblyFiles/EcoOS/aarch64_gcc_13_2_1 && \
./run.sh
```

Нужны GNU Make, QEMU с `qemu-system-aarch64`, AArch64 GCC и Eco.Framework. На macOS с Apple Silicon оба Makefile ищут SDK в `../Dev/Eco.Framework`, а xPack GCC 13.2.1 в `../Dev/toolchain/xpack-aarch64-none-elf-gcc-13.2.1-1.1/bin`. Пути здесь указаны относительно корня проекта. Для другой установки задайте абсолютные пути в `ECO_FRAMEWORK` и `CROSS_COMPILE` (префикс до `gcc`, например `/opt/toolchain/bin/aarch64-none-elf-`). Сам образ запускается только с QEMU.

При запуске ядро печатает заголовок `Eco OS | Lab 4 | Fibonacci buddy system` в терминале через UART0. В терминале и в окне QEMU размером 800×600 видны шесть тестов памяти и отдельная строка `ACOM: interfaces and factory`. Она проверяет переходы между интерфейсами менеджера и фабрики, единый `IEcoUnknown`, баланс ссылок и отказы на неподдерживаемые запросы. Последняя строка `PASS: Fibonacci manager active (512 KiB)` означает, что клиент сверил идентичность выбранного шиной менеджера через `IID_IEcoUnknown` и выделил 1024 байта из его рабочей кучи. Чтобы завершить демонстрацию, закройте окно QEMU.

Для проверки в одном терминале используйте `./run.sh -display none`. В обоих режимах результаты тестов идут в терминал, а события Mailbox и диагностика QEMU записываются в `qemu.log` в корне проекта.

## Файлы

- [Alloc, Free и Realloc](Eco.MemoryManager1Lab/SourceFiles/CEcoMemoryAllocator1Lab.c) — выбор класса, деление и слияние.
- [Менеджер памяти](Eco.MemoryManager1Lab/SourceFiles/CEcoMemoryManager1Lab.c) — инициализация пула, статистика, таблицы интерфейсов.
- [Проверки ACOM](Eco.MemoryManager1Lab/UnitTestFiles/ACOMTest.c) используют публичные интерфейсы SDK.
- [UnitTest](Eco.MemoryManager1Lab/UnitTestFiles/FibonacciTest.c) и [EcoMain](MySimpleEcoOS/SourceFiles/MySimpleEcoOS.c) — примеры через интерфейсы Eco и подключение к шине.
- [Собранная библиотека](Eco.MemoryManager1Lab/BuildFiles/EcoOS/arm64-v8a/StaticRelease/), [образ ядра](MySimpleEcoOS/AssemblyFiles/EcoOS/aarch64_gcc_13_2_1/kernel8.img) и [отчёт Word](report/EcoLab4.docx).
