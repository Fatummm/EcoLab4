/*
 * <кодировка символов>
 *   Cyrillic (UTF-8 with signature) - Codepage 65001
 * </кодировка символов>
 *
 * <сводка>
 *   IEcoMemoryAllocator1
 * </сводка>
 *
 * <описание>
 *   Данный исходный код описывает реализацию интерфейсов IEcoMemoryAllocator1
 * </описание>
 *
 * <автор>
 *   Copyright (c) 2016 Vladimir Bashev. All rights reserved.
 * </автор>
 *
 */

#include "CEcoMemoryManager1Lab.h"
#include "CEcoMemoryAllocator1Lab.h"

static CEcoMemoryManager1Lab_623E1838* manager(IEcoMemoryAllocator1* me) {
    return (CEcoMemoryManager1Lab_623E1838*)((char_t*)me -
        __builtin_offsetof(CEcoMemoryManager1Lab_623E1838, m_pVTblIMem));
}

int16_t ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_QueryInterface(IEcoMemoryAllocator1* me, const UGUID* riid, void** ppv) {
    if (!me) {
        if (ppv) *ppv = 0;
        return ERR_ECO_POINTER;
    }
    IEcoMemoryManager1* mgr = (IEcoMemoryManager1*)manager(me);
    return mgr->pVTbl->QueryInterface(mgr, riid, ppv);
}

uint32_t ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_AddRef(IEcoMemoryAllocator1* me) {
    if (!me) return (uint32_t)-1;
    IEcoMemoryManager1* mgr = (IEcoMemoryManager1*)manager(me);
    return mgr->pVTbl->AddRef(mgr);
}

uint32_t ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_Release(IEcoMemoryAllocator1* me) {
    if (!me) return (uint32_t)-1;
    IEcoMemoryManager1* mgr = (IEcoMemoryManager1*)manager(me);
    return mgr->pVTbl->Release(mgr);
}

/* Обход только действующих листьев. Внутренний адрес и уже освобождённый блок пропускаются. */
static FibBlock* findUsed(CEcoMemoryManager1Lab_623E1838* mgr, void* pv) {
    char_t* cursor = mgr->m_pHeapStart;
    while (cursor != mgr->m_pHeapEnd) {
        FibBlock* block = (FibBlock*)cursor;
        if (block + 1 == pv && block->requested) return block;
        cursor += mgr->classSize[block->rank];
    }
    return 0;
}

void* ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_Alloc(IEcoMemoryAllocator1* me, uint32_t size) {
    if (!me || !size) return 0;
    CEcoMemoryManager1Lab_623E1838* mgr = manager(me);
    FibBlock* best = 0;
    char_t* cursor = mgr->m_pHeapStart;
    while (cursor != mgr->m_pHeapEnd) {
        FibBlock* block = (FibBlock*)cursor;
        uint32_t span = mgr->classSize[block->rank];
        if (!block->requested && size <= span - sizeof(FibBlock) &&
            (!best || block->rank < best->rank)) {
            best = block;
        }
        cursor += span;
    }
    if (!best) return 0;

    /* Слайд 29. Слева L(i-2), справа L(i-1). */
    while (best->rank >= 2 && size <= mgr->classSize[best->rank - 1] - sizeof(FibBlock)) {
        uint32_t leftRank = best->rank - 2;
        uint32_t leftSize = mgr->classSize[leftRank];
        uint64_t path = best->path << 1;
        FibBlock* right = (FibBlock*)((char_t*)best + leftSize);
        *best = (FibBlock){path, leftRank, 0};
        *right = (FibBlock){path + 1, leftRank + 1, 0};
        if (size > leftSize - sizeof(FibBlock)) best = right;
    }
    best->requested = size;
    ++mgr->m_iBlockNum;
    mgr->m_iAllocSize += mgr->classSize[best->rank];
    return best + 1;
}

void ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_Free(IEcoMemoryAllocator1* me, void* pv) {
    if (!me || !pv) return;
    CEcoMemoryManager1Lab_623E1838* mgr = manager(me);
    FibBlock* block = findUsed(mgr, pv);
    if (!block) return;
    block->requested = 0;
    --mgr->m_iBlockNum;
    mgr->m_iAllocSize -= mgr->classSize[block->rank];

    while (block->path != 1) {
        bool_t right = block->path & 1;
        uint32_t buddyRank = right ? block->rank - 1 : block->rank + 1;
        FibBlock* buddy = right ? (FibBlock*)((char_t*)block - mgr->classSize[buddyRank])
                                : (FibBlock*)((char_t*)block + mgr->classSize[block->rank]);
        if (buddy->requested || buddy->rank != buddyRank || buddy->path != (block->path ^ 1)) break;
        uint32_t parentRank = right ? block->rank + 1 : block->rank + 2;
        if (right) block = buddy;
        block->rank = parentRank;
        block->path >>= 1;
    }
}

void* ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_Realloc(IEcoMemoryAllocator1* me, void* pv, uint32_t size) {
    if (!me) return 0;
    if (!pv) return me->pVTbl->Alloc(me, size);
    if (!size) {
        me->pVTbl->Free(me, pv);
        return 0;
    }
    CEcoMemoryManager1Lab_623E1838* mgr = manager(me);
    FibBlock* block = findUsed(mgr, pv);
    if (!block) return 0;
    if (size <= mgr->classSize[block->rank] - sizeof(FibBlock)) {
        block->requested = size;
        return pv;
    }
    void* next = me->pVTbl->Alloc(me, size);
    if (next) {
        me->pVTbl->Copy(me, next, pv, block->requested);
        me->pVTbl->Free(me, pv);
    }
    return next;
}

void* ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_Copy(IEcoMemoryAllocator1* me, void* dst, void* src, uint32_t size) {
    byte_t* d = dst;
    byte_t* s = src;
    if (!me || !d || !s) return 0;
    if ((uint64_t)d > (uint64_t)s) {
        while (size) { --size; d[size] = s[size]; }
    } else {
        for (uint32_t i = 0; i < size; ++i) d[i] = s[i];
    }
    return dst;
}

void* ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_Fill(IEcoMemoryAllocator1* me, void* dst, char_t value, uint32_t size) {
    if (!me || !dst) return 0;
    for (uint32_t i = 0; i < size; ++i) ((byte_t*)dst)[i] = (byte_t)value;
    return dst;
}

int16_t ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_Compare(IEcoMemoryAllocator1* me, void* pv1, void* pv2, uint32_t size) {
    byte_t* a = pv1;
    byte_t* b = pv2;
    if (!me || !a || !b) return ERR_ECO_POINTER;
    for (uint32_t i = 0; i < size; ++i) {
        if (a[i] != b[i]) return (int16_t)a[i] - (int16_t)b[i];
    }
    return 0;
}

uint32_t ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_RetrieveSize(IEcoMemoryAllocator1* me, void* pv) {
    if (!me || !pv) return 0;
    FibBlock* block = findUsed(manager(me), pv);
    return block ? block->requested : 0;
}
