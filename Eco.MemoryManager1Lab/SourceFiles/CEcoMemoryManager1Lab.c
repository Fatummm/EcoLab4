/*
 * <кодировка символов>
 *   Cyrillic (UTF-8 with signature) - Codepage 65001
 * </кодировка символов>
 *
 * <сводка>
 *   CEcoMemoryManager1Lab_623E1838
 * </сводка>
 *
 * <описание>
 *   Данный исходный код описывает реализацию интерфейсов CEcoMemoryManager1Lab_623E1838
 * </описание>
 *
 * <автор>
 *   Copyright (c) 2018 Vladimir Bashev. All rights reserved.
 * </автор>
 *
 */

#include "IEcoSystem1.h"
#include "CEcoMemoryManager1Lab.h"
#include "CEcoMemoryAllocator1Lab.h"


/*
 *
 * <сводка>
 *   Функция QueryInterface
 * </сводка>
 *
 * <описание>
 *   Функция QueryInterface для интерфейса IEcoMemoryManager1Lab
 * </описание>
 *
 */
static int16_t ECOCALLMETHOD CEcoMemoryManager1Lab_623E1838_QueryInterface(/* in */ IEcoMemoryManager1Ptr_t me, /* in */ const UGUID* riid, /* out */ voidptr_t* ppv) {
    CEcoMemoryManager1Lab_623E1838* pCMe = (CEcoMemoryManager1Lab_623E1838*)me;

    if (!ppv) return ERR_ECO_POINTER;
    *ppv = 0;
    if (!me || !riid) return ERR_ECO_POINTER;

    if (IsEqualUGUID(riid, &IID_IEcoUnknown) || IsEqualUGUID(riid, &IID_IEcoMemoryManager1)) {
        *ppv = &pCMe->m_pVTblIMgr;
    }
    else if (IsEqualUGUID(riid, &IID_IEcoMemoryAllocator1)) {
        *ppv = &pCMe->m_pVTblIMem;
    }
    else return ERR_ECO_NOINTERFACE;
    me->pVTbl->AddRef(me);
    return ERR_ECO_SUCCESS;
}

/*
 *
 * <сводка>
 *   Функция AddRef
 * </сводка>
 *
 * <описание>
 *   Функция AddRef для интерфейса IEcoMemoryManager1Lab
 * </описание>
 *
 */
static uint32_t ECOCALLMETHOD CEcoMemoryManager1Lab_623E1838_AddRef(/* in */ IEcoMemoryManager1Ptr_t me) {
    CEcoMemoryManager1Lab_623E1838* pCMe = (CEcoMemoryManager1Lab_623E1838*)me;

    /* Проверка указателя */
    if (me == 0 ) {
        return -1;
    }

    return atomicincrement_int32_t(&pCMe->m_cRef);
}

/*
 *
 * <сводка>
 *   Функция Release
 * </сводка>
 *
 * <описание>
 *   Функция Release для интерфейса IEcoMemoryManager1Lab
 * </описание>
 *
 */
static uint32_t ECOCALLMETHOD CEcoMemoryManager1Lab_623E1838_Release(/* in */ IEcoMemoryManager1Ptr_t me) {
    CEcoMemoryManager1Lab_623E1838* pCMe = (CEcoMemoryManager1Lab_623E1838*)me;

    /* Проверка указателя */
    if (me == 0 ) {
        return -1;
    }

    /* Уменьшение счетчика ссылок на компонент */
    uint32_t refs = atomicdecrement_int32_t(&pCMe->m_cRef);

    /* В случае обнуления счетчика, освобождение данных экземпляра */
    if (!refs) {
        deleteCEcoMemoryManager1Lab_623E1838(me);
    }
    return refs;
}

/*
 *
 * <сводка>
 *   Функция Init
 * </сводка>
 *
 * <описание>
 *   Функция
 * </описание>
 *
 */
static int16_t ECOCALLMETHOD CEcoMemoryManager1Lab_623E1838_Init(/* in */ IEcoMemoryManager1Ptr_t me, /* in */ voidptr_t startAddress, /* in */ uint32_t size) {
    CEcoMemoryManager1Lab_623E1838* pCMe = (CEcoMemoryManager1Lab_623E1838*)me;

    uint32_t skip = (0u - (uint64_t)startAddress) & 15u;
    uint32_t rank = 1;
    char_t* cursor;

    if (!me || !startAddress || pCMe->m_iBlockNum || size < skip + FIB_UNIT ||
        (uint64_t)startAddress + size < (uint64_t)startAddress) {
        return -1;
    }
    size = ((size - skip) / FIB_UNIT) * FIB_UNIT;
    cursor = (char_t*)startAddress + skip;
    pCMe->m_pHeapStart = cursor;
    pCMe->m_pHeapEnd = cursor + size;
    pCMe->m_iHeapSize = size;
    pCMe->classSize[0] = pCMe->classSize[1] = FIB_UNIT;
    while (pCMe->classSize[rank - 1] <= size - pCMe->classSize[rank]) {
        pCMe->classSize[rank + 1] = pCMe->classSize[rank] + pCMe->classSize[rank - 1];
        ++rank;
    }
    /* Произвольный размер пула раскладываем на независимые корни. */
    while (size) {
        while (pCMe->classSize[rank] > size) {
            --rank;
        }
        *(FibBlock*)cursor = (FibBlock){1, rank, 0};
        size -= pCMe->classSize[rank];
        cursor += pCMe->classSize[rank];
    }
    return 0;
}

/*
 *
 * <сводка>
 *   Функция get_Status
 * </сводка>
 *
 * <описание>
 *   Функция
 * </описание>
 *
 */
static bool_t ECOCALLMETHOD CEcoMemoryManager1Lab_623E1838_get_Status(/* in */ IEcoMemoryManager1Ptr_t me, /* in | out */ ECOMEMORYMANAGER1STATUS* status) {
    CEcoMemoryManager1Lab_623E1838* pCMe = (CEcoMemoryManager1Lab_623E1838*)me;

    /* Проверка указателей */
    if (me == 0 || status == 0) {
        return 0;
    }

    status->lowAddr = (uint32_t)((uint64_t)pCMe->m_pHeapStart);
    status->highAddr = (uint32_t)((uint64_t)pCMe->m_pHeapStart >> 32);
    status->totalSize = pCMe->m_iHeapSize;
    status->freeSize = status->totalSize - pCMe->m_iAllocSize;
    status->usedBlocks = pCMe->m_iBlockNum;

    return 1;
}

/*
 *
 * <сводка>
 *   Функция get_UsedBlocks
 * </сводка>
 *
 * <описание>
 *   Функция
 * </описание>
 *
 */
static bool_t ECOCALLMETHOD CEcoMemoryManager1Lab_623E1838_get_UsedBlocks(/* in */ IEcoMemoryManager1Ptr_t me, /* in | out */ ECOMEMORYMANAGER1BLOCK* blocks, /* in | out */ uint32_t* sizeInBlocks) {
    CEcoMemoryManager1Lab_623E1838* pCMe = (CEcoMemoryManager1Lab_623E1838*)me;
    uint32_t count = 0;
    char_t* cursor;
    if (!me || !sizeInBlocks) {
        return 0;
    }
    if (!blocks || *sizeInBlocks < pCMe->m_iBlockNum) {
        *sizeInBlocks = pCMe->m_iBlockNum;
        return blocks == 0;
    }
    for (cursor = pCMe->m_pHeapStart; cursor != pCMe->m_pHeapEnd; ) {
        FibBlock* block = (FibBlock*)cursor;
        if (block->requested) {
            uint64_t addr = (uint64_t)(block + 1);
            blocks[count++] = (ECOMEMORYMANAGER1BLOCK){(uint32_t)addr, (uint32_t)(addr >> 32), block->requested};
        }
        cursor += pCMe->classSize[block->rank];
    }
    *sizeInBlocks = count;
    return 1;
}

/*
 *
 * <сводка>
 *   Функция Init
 * </сводка>
 *
 * <описание>
 *   Функция инициализации экземпляра
 * </описание>
 *
 */
int16_t ECOCALLMETHOD initCEcoMemoryManager1Lab_623E1838(void* me, void* pIUnkSystem) {
    return me ? ERR_ECO_SUCCESS : ERR_ECO_POINTER;
}

/* Create Virtual Table */
static IEcoMemoryManager1VTbl g_x00000000000000000000B00000000101VTbl_623E1838 = {
    CEcoMemoryManager1Lab_623E1838_QueryInterface,
    CEcoMemoryManager1Lab_623E1838_AddRef,
    CEcoMemoryManager1Lab_623E1838_Release,
    CEcoMemoryManager1Lab_623E1838_Init,
    CEcoMemoryManager1Lab_623E1838_get_Status,
    CEcoMemoryManager1Lab_623E1838_get_UsedBlocks
};

/* Create Virtual Table */
static IEcoMemoryAllocator1VTbl g_x00000000000000000000B00000000102VTbl_623E1838 = {
    CEcoMemoryAllocator1Lab_623E1838_QueryInterface,
    CEcoMemoryAllocator1Lab_623E1838_AddRef,
    CEcoMemoryAllocator1Lab_623E1838_Release,
    CEcoMemoryAllocator1Lab_623E1838_Alloc,
    CEcoMemoryAllocator1Lab_623E1838_Free,
    CEcoMemoryAllocator1Lab_623E1838_Realloc,
    CEcoMemoryAllocator1Lab_623E1838_Copy,
    CEcoMemoryAllocator1Lab_623E1838_Fill,
    CEcoMemoryAllocator1Lab_623E1838_Compare,
    CEcoMemoryAllocator1Lab_623E1838_RetrieveSize
};

/*
 *
 * <сводка>
 *   Функция Create
 * </сводка>
 *
 * <описание>
 *   Функция создания экземпляра
 * </описание>
 *
 */
int16_t ECOCALLMETHOD createCEcoMemoryManager1Lab_623E1838(void* pIUnkSystem, void* pIUnkOuter, void** ppIMemMgr) {
    static CEcoMemoryManager1Lab_623E1838 instance = {
        .m_pVTblIMgr = &g_x00000000000000000000B00000000101VTbl_623E1838,
        .m_pVTblIMem = &g_x00000000000000000000B00000000102VTbl_623E1838
    };
    if (!ppIMemMgr) return ERR_ECO_POINTER;
    *ppIMemMgr = 0;
    if (pIUnkOuter) return ERR_ECO_NOAGGREGATION;
    IEcoMemoryManager1* mgr = (IEcoMemoryManager1*)&instance;
    mgr->pVTbl->AddRef(mgr);
    *ppIMemMgr = mgr;
    return ERR_ECO_SUCCESS;
}

/*
 *
 * <сводка>
 *   Функция Delete
 * </сводка>
 *
 * <описание>
 *   Функция освобождения экземпляра
 * </описание>
 *
 */
void ECOCALLMETHOD deleteCEcoMemoryManager1Lab_623E1838(/* in */ IEcoMemoryManager1* pIMemMgr) {
    /* Сам пул предоставил клиент. С последней ссылкой сбрасываем только состояние менеджера. */
    CEcoMemoryManager1Lab_623E1838* mgr = (CEcoMemoryManager1Lab_623E1838*)pIMemMgr;
    mgr->m_iBlockNum = 0;
    mgr->m_iAllocSize = 0;
    mgr->m_iHeapSize = 0;
    mgr->m_pHeapStart = 0;
    mgr->m_pHeapEnd = 0;
}
