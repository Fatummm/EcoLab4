/* EcoMain и последовательность подключения VFB адаптированы из MySimpleEcoOS,
 * Copyright (c) 2018 Vladimir Bashev. */
#include "IEcoSystem1.h"
#include "IdEcoInterfaceBus1.h"
#include "IEcoInterfaceBus1MemExt.h"
#include "IdEcoMemoryManager1Lab.h"
#include "IdEcoIPCCMailbox1.h"
#include "DefEcoIPCCMailbox1BCM283x.h"
#include "IdEcoVFB1.h"
#include "IEcoVBIOS1Video.h"
#include "FibonacciTest.h"
#include "ACOMTest.h"

extern byte_t __heap_start__[], __heap_end__[];

/* Как в SetScreenResolution из MySimpleEcoOS: задаём оба размера до создания VFB. */
static bool_t setScreenResolution(IEcoInterfaceBus1* bus, uint32_t width, uint32_t height) {
    IEcoIPCCMailbox1* mailbox = 0;
    uint32_t reply[5] = {0};
    if (bus->pVTbl->QueryComponent(bus, &CID_EcoIPCCMailbox1, 0, &IID_IEcoIPCCMailbox1, (void**)&mailbox)) return 0;
    bool_t ok = !mailbox->pVTbl->ProcessingByArgs(mailbox, ECO_MB_CHANNEL_PROPERTY_ARM, reply, 5,
                    ECO_MB_CHANNEL_PROPERTY_SET_PHYSICAL_WIDTH_HEIGHT, 8, 8, width, height) &&
                !mailbox->pVTbl->ProcessingByArgs(mailbox, ECO_MB_CHANNEL_PROPERTY_ARM, reply, 5,
                    ECO_MB_CHANNEL_PROPERTY_SET_VIRTUAL_WIDTH_HEIGHT, 8, 8, width, height);
    mailbox->pVTbl->Release(mailbox);
    return ok;
}

static IEcoVBIOS1Video* openVideo(IEcoInterfaceBus1* bus) {
    IEcoVFB1* vfb = 0;
    IEcoVBIOS1Video* video = 0;
    if (setScreenResolution(bus, 800, 600) &&
        !bus->pVTbl->QueryComponent(bus, &CID_EcoVFB1, 0, &IID_IEcoVFB1, (void**)&vfb)) {
        if (!vfb->pVTbl->Create(vfb, 0, 0, 800, 600)) {
            vfb->pVTbl->QueryInterface(vfb, &IID_IEcoVBIOS1Video, (void**)&video);
        }
        vfb->pVTbl->Release(vfb);
    }
    return video;
}

static bool_t checkSystemHeap(IEcoInterfaceBus1* bus, IEcoInterfaceBus1MemExt* ext, IEcoMemoryManager1* mgr) {
    IEcoMemoryAllocator1* active = 0;
    const UGUID* cid = ext->pVTbl->get_Manager(ext);
    if (!cid || bus->pVTbl->QueryComponent(bus, cid, 0, &IID_IEcoMemoryAllocator1, (void**)&active)) return 0;
    void* p = active->pVTbl->Alloc(active, 1024);
    bool_t ok = p && (uint64_t)p >= (uint64_t)__heap_start__ && (uint64_t)p <= (uint64_t)__heap_end__ - 1024 &&
                SameEcoObject((IEcoUnknown*)mgr, (IEcoUnknown*)active);
    active->pVTbl->Free(active, p);
    active->pVTbl->Release(active);
    return ok;
}

static char_t title[] = "Eco OS | Lab 4 | Fibonacci buddy system";
static LabTestResult tests[FIBONACCI_TEST_COUNT + 1];
static char_t* summary;
static IEcoVBIOS1Video* video;

static void screenWrite(IEcoVBIOS1Video* video, uint8_t column, uint8_t row, uint8_t color, char_t* text) {
    if (!video) return;
    uint16_t length = 0;
    while (text[length]) ++length;
    video->pVTbl->WriteString(video, 0, 0, column, row, color, text, length);
}

/* Клиент обращается к менеджеру, почтовому ящику и экрану через интерфейсы Eco. */
int16_t EcoMain(IEcoUnknown* pIUnk) {
    IEcoInterfaceBus1* bus = 0;
    IEcoInterfaceBus1MemExt* ext = 0;
    IEcoMemoryManager1* mgr = 0;
    IEcoMemoryAllocator1* mem = 0;
    IEcoComponentFactory* busFactory = GetIEcoComponentFactoryPtr_00000000000000000000000042757331;
    IEcoComponentFactory* labFactory = GetIEcoComponentFactoryPtr_81589BFED0B84B1194524BEE623E1838;
    summary = "FAIL: interface bus";
    if (busFactory->pVTbl->Alloc(busFactory, 0, 0, &IID_IEcoInterfaceBus1, (void**)&bus))
        return -1;

    summary = "FAIL: component registration";
    if (bus->pVTbl->RegisterComponent(bus, &CID_EcoMemoryManager1Lab, (IEcoUnknown*)labFactory) ||
        bus->pVTbl->RegisterComponent(bus, &CID_EcoIPCCMailbox1, (IEcoUnknown*)GetIEcoComponentFactoryPtr_F10BC39A4F2143CF8A1E104650A2C302) ||
        bus->pVTbl->RegisterComponent(bus, &CID_EcoVFB1, (IEcoUnknown*)GetIEcoComponentFactoryPtr_939B1DCDB6404F7D9C072291AF252188))
        goto failed;

    summary = "FAIL: memory manager";
    if (bus->pVTbl->QueryInterface(bus, &IID_IEcoInterfaceBus1MemExt, (void**)&ext) ||
        bus->pVTbl->QueryComponent(bus, &CID_EcoMemoryManager1Lab, 0, &IID_IEcoMemoryManager1, (void**)&mgr) ||
        mgr->pVTbl->QueryInterface(mgr, &IID_IEcoMemoryAllocator1, (void**)&mem))
        goto failed;

    bool_t memoryOk = RunFibonacciTests(mgr, mem, tests);
    bool_t acomOk = TestACOM(bus, mgr, labFactory);
    tests[FIBONACCI_TEST_COUNT] = (LabTestResult){"ACOM: interfaces and factory", acomOk};

    /* UnitTest освободил свой пул. Теперь менеджеру принадлежит рабочая куча ОС. */
    if (mgr->pVTbl->Init(mgr, __heap_start__, (uint32_t)((uint64_t)__heap_end__ - (uint64_t)__heap_start__)) ||
        ext->pVTbl->set_Manager(ext, &CID_EcoMemoryManager1Lab))
        goto failed;
    video = openVideo(bus);
    bool_t passed = memoryOk && acomOk && checkSystemHeap(bus, ext, mgr);
    if (passed) summary = "PASS: Fibonacci manager active (512 KiB)";
    mem->pVTbl->Release(mem);
    ext->pVTbl->Release(ext);
    /* ОС держит ссылки на шину, менеджер рабочей кучи и экран до выключения. */

    screenWrite(video, 2, 1, CHARACTER_ATTRIBUTE_FORE_COLOR_YELLOW, title);
    for (uint32_t i = 0; i < sizeof(tests) / sizeof(tests[0]); ++i) {
        screenWrite(video, 2, 3 + i, CHARACTER_ATTRIBUTE_FORE_COLOR_WHITTE, tests[i].title);
        screenWrite(video, 43, 3 + i,
                    tests[i].passed ? CHARACTER_ATTRIBUTE_FORE_COLOR_LIGHT_GREEN : CHARACTER_ATTRIBUTE_FORE_COLOR_LIGHT_RED,
                    tests[i].passed ? "PASS" : "FAIL");
    }
    screenWrite(video, 2, 10, passed ? CHARACTER_ATTRIBUTE_FORE_COLOR_LIGHT_GREEN : CHARACTER_ATTRIBUTE_FORE_COLOR_LIGHT_RED, summary);
    return passed ? 0 : -1;

failed:
    if (mem) mem->pVTbl->Release(mem);
    if (mgr) mgr->pVTbl->Release(mgr);
    if (ext) ext->pVTbl->Release(ext);
    bus->pVTbl->Release(bus);
    return -1;
}

extern uint32_t GET32(uint32_t address);
extern void PUT32(uint32_t address, uint32_t value);
#define UART0_BASE 0x3f201000u

static void writeUART0(const char_t* text) {
    while (*text) {
        while (GET32(UART0_BASE + 0x18) & (1u << 5)) {} /* UARTFR.TXFF */
        PUT32(UART0_BASE, (byte_t)*text++);
    }
}

/* Обвязка платы. До входа в EcoMain объявляем загрузку, после выхода дублируем результаты в терминал. */
void StartRaspberryPi(void) {
    PUT32(UART0_BASE + 0x2c, 3u << 5);        /* UARTLCR_H: 8 бит */
    PUT32(UART0_BASE + 0x30, (1u << 8) | 1);  /* UARTCR: TXE | UARTEN */
    writeUART0(title);
    writeUART0("\r\n");
    EcoMain(0);
    if (!video) writeUART0("VFB unavailable; results on UART0\r\n");
    for (uint32_t i = 0; i < sizeof(tests) / sizeof(tests[0]) && tests[i].title; ++i) {
        writeUART0(tests[i].passed ? "PASS  " : "FAIL  ");
        writeUART0(tests[i].title);
        writeUART0("\r\n");
    }
    writeUART0(summary);
    writeUART0("\r\n");
    for (;;) __asm__ volatile ("wfe");
}
