#include "FibonacciTest.h"

static byte_t pool[13 * 32] __attribute__((aligned(16)));

static bool_t statusIs(IEcoMemoryManager1* mgr, uint32_t count, uint32_t freeBytes) {
    ECOMEMORYMANAGER1STATUS s;
    return mgr->pVTbl->get_Status(mgr, &s) && s.usedBlocks == count && s.freeSize == freeBytes;
}

static bool_t allocationFails(IEcoMemoryAllocator1* mem, uint32_t size) {
    void* unexpected = mem->pVTbl->Alloc(mem, size);
    if (!unexpected) return 1;
    mem->pVTbl->Free(mem, unexpected);
    return 0;
}

/* Лекция 10, слайды 12–21. Сохраняем порядок всех Alloc и Free. */
static bool_t lecture(IEcoMemoryManager1* mgr, IEcoMemoryAllocator1* m) {
    IEcoMemoryAllocator1VTbl* v = m->pVTbl;
    byte_t* p1 = v->Alloc(m, 30);
    void* p2 = v->Alloc(m, 10);
    void* p3 = v->Alloc(m, 40);
    if (!p1 || !p2 || !p3) {
        v->Free(m, p3);
        v->Free(m, p2);
        v->Free(m, p1);
        return 0;
    }
    v->Fill(m, p1, 0x55, 30);
    v->Free(m, p2);
    void* p4 = v->Alloc(m, 60);
    v->Free(m, p3);
    void* p5 = v->Alloc(m, 20);
    ECOMEMORYMANAGER1BLOCK blocks[3];
    uint32_t count = 3;
    bool_t ok = p4 && p5 && mgr->pVTbl->get_UsedBlocks(mgr, blocks, &count) && count == 3;
    uint32_t seen = 0;
    for (uint32_t i = 0; ok && i < count; ++i) {
        uint64_t addr = ((uint64_t)blocks[i].highAddr << 32) | blocks[i].lowAddr;
        if (addr == (uint64_t)p1 && blocks[i].size == 30) seen |= 1;
        if (addr == (uint64_t)p4 && blocks[i].size == 60) seen |= 2;
        if (addr == (uint64_t)p5 && blocks[i].size == 20) seen |= 4;
    }
    ok = ok && seen == 7;
    for (uint32_t i = 0; i < 30; ++i) ok = ok && p1[i] == 0x55;
    v->Free(m, p1);
    v->Free(m, p4);
    v->Free(m, p5);
    return ok && statusIs(mgr, 0, sizeof(pool));
}

static bool_t splitAndMerge(IEcoMemoryManager1* mgr, IEcoMemoryAllocator1* m) {
    IEcoMemoryAllocator1VTbl* v = m->pVTbl;
    byte_t* left = v->Alloc(m, 144);
    byte_t* right = v->Alloc(m, 240);
    bool_t ok = left == pool + 16 && right == left + 5 * 32 &&
                statusIs(mgr, 2, 0) && allocationFails(m, 1);
    v->Free(m, right);
    v->Free(m, left);
    void* root = v->Alloc(m, 400);
    ok = ok && root == left && statusIs(mgr, 1, 0);
    v->Free(m, root);
    return ok && statusIs(mgr, 0, sizeof(pool));
}

static bool_t differentParents(IEcoMemoryManager1* mgr, IEcoMemoryAllocator1* m) {
    IEcoMemoryAllocator1VTbl* v = m->pVTbl;
    void* left = v->Alloc(m, 80);    /* 8 = 3 + (2 + 3) */
    void* middle = v->Alloc(m, 48);
    void* right = v->Alloc(m, 80);
    bool_t ok = left && middle && right && statusIs(mgr, 3, 0);
    v->Free(m, left);
    v->Free(m, middle);
    ok = ok && statusIs(mgr, 1, 160) && allocationFails(m, 144);
    v->Free(m, right);
    void* root = v->Alloc(m, 240);
    ok = ok && root == left;
    v->Free(m, root);
    return ok;
}

static bool_t resize(IEcoMemoryManager1* mgr, IEcoMemoryAllocator1* m) {
    IEcoMemoryAllocator1VTbl* v = m->pVTbl;
    byte_t expected[10];
    byte_t* p = v->Realloc(m, 0, sizeof(expected));
    if (!p) return 0;
    for (uint32_t i = 0; i < sizeof(expected); ++i) p[i] = expected[i] = (byte_t)i;
    byte_t* grown = v->Realloc(m, p, 60);
    if (!grown) { v->Free(m, p); return 0; }
    bool_t ok = grown != p && v->RetrieveSize(m, grown) == 60 &&
                !v->Compare(m, grown, expected, sizeof(expected)) && !v->Realloc(m, grown, 0xffffffffu) &&
                v->RetrieveSize(m, grown) == 60 && !v->Compare(m, grown, expected, sizeof(expected));
    ok = ok && v->Realloc(m, grown, 6) == grown && v->RetrieveSize(m, grown) == 6;
    v->Realloc(m, grown, 0);
    return ok && statusIs(mgr, 0, sizeof(pool));
}

static bool_t exhaustion(IEcoMemoryManager1* mgr, IEcoMemoryAllocator1* m) {
    IEcoMemoryAllocator1VTbl* v = m->pVTbl;
    byte_t* slots[13];
    bool_t ok = allocationFails(m, 0);
    for (uint32_t i = 0; i < 13; ++i) {
        slots[i] = v->Alloc(m, 16);
        if (!slots[i]) {
            while (i) v->Free(m, slots[--i]);
            return 0;
        }
        ok = ok && ((uint64_t)slots[i] & 15) == 0;
        v->Fill(m, slots[i], (char_t)i, 16);
    }
    ok = ok && allocationFails(m, 1) && statusIs(mgr, 13, 0);
    for (uint32_t i = 0; i < 13; ++i) {
        uint32_t j = (i * 5) % 13;
        for (uint32_t k = 0; k < 16; ++k) ok = ok && slots[j][k] == j;
        v->Free(m, slots[j]);
    }
    void* root = v->Alloc(m, 400);
    ok = ok && root && statusIs(mgr, 1, 0);
    v->Free(m, root);
    return ok;
}

static bool_t forest(IEcoMemoryManager1* mgr, IEcoMemoryAllocator1* m) {
    /* После выравнивания остаётся 12 квантов = 8 + 3 + 1. */
    IEcoMemoryAllocator1VTbl* v = m->pVTbl;
    void* a = v->Alloc(m, 240);
    void* b = v->Alloc(m, 80);
    void* c = v->Alloc(m, 16);
    bool_t ok = a && b && c && statusIs(mgr, 3, 0);
    v->Free(m, a);
    v->Free(m, b);
    v->Free(m, c);
    return ok && statusIs(mgr, 0, 384) && allocationFails(m, 241);
}

bool_t RunFibonacciTests(IEcoMemoryManager1* mgr, IEcoMemoryAllocator1* mem, LabTestResult results[]) {
    static const struct {
        char_t* title;
        uint32_t offset, size;
        bool_t (*run)(IEcoMemoryManager1*, IEcoMemoryAllocator1*);
    } cases[] = {
        {"Alloc / Free (lecture 10)", 0, sizeof(pool), lecture},
        {"Split 13 -> 5 + 8, merge -> 13", 0, sizeof(pool), splitAndMerge},
        {"Adjacent blocks with different parents", 0, 8 * 32, differentParents},
        {"Realloc, copy and out-of-memory", 0, sizeof(pool), resize},
        {"13 minimum blocks, shuffled frees", 0, sizeof(pool), exhaustion},
        {"Unaligned pool: 12 = 8 + 3 + 1", 1, sizeof(pool) - 1, forest},
    };
    _Static_assert(sizeof(cases) / sizeof(cases[0]) == FIBONACCI_TEST_COUNT, "Fibonacci test count");
    bool_t passed = 1;
    for (uint32_t i = 0; i < FIBONACCI_TEST_COUNT; ++i) {
        bool_t ok = mgr->pVTbl->Init(mgr, pool + cases[i].offset, cases[i].size) == 0 &&
                    cases[i].run(mgr, mem);
        results[i] = (LabTestResult){cases[i].title, ok};
        passed = passed && ok;
    }
    return passed;
}
