/*
 * <кодировка символов>
 *   Cyrillic (UTF-8 with signature) - Codepage 65001
 * </кодировка символов>
 *
 * <сводка>
 *   CEcoMemoryManager1Lab
 * </сводка>
 *
 * <описание>
 *   Данный заголовок описывает реализацию компонента CEcoMemoryManager1Lab
 * </описание>
 *
 * <автор>
 *   Copyright (c) 2018 Vladimir Bashev. All rights reserved.
 * </автор>
 *
 */

#ifndef __C_ECO_MEMORY_MANAGER_1_LAB_H__
#define __C_ECO_MEMORY_MANAGER_1_LAB_H__

#include "IEcoMemoryManager1.h"
#include "IEcoSystem1.h"
/* Один минимальный блок содержит заголовок и 16 байт данных. */
#define FIB_UNIT 32u
typedef struct FibBlock {
    uint64_t path;       /* Корень = 1, лево = 2p, право = 2p + 1. */
    uint32_t rank;
    uint32_t requested;  /* 0 у свободного листа. */
} FibBlock;

typedef struct CEcoMemoryManager1Lab_623E1838 {

    /* Таблица функций интерфейса IEcoMemoryManager1 */
    IEcoMemoryManager1VTbl* m_pVTblIMgr;

    /* Таблица функций интерфейса IEcoMemoryAllocator1 */
    IEcoMemoryAllocator1VTbl* m_pVTblIMem;

    /* Счетчик ссылок */
    uint32_t m_cRef;

    /* Данные экземпляра */
    uint32_t m_iBlockNum;
    uint32_t m_iHeapSize;
    uint32_t m_iAllocSize;
    char_t* m_pHeapStart;
    char_t* m_pHeapEnd;
    uint32_t classSize[40]; /* F(40) × 32 помещается в uint32_t, F(41) × 32 уже больше. */

} CEcoMemoryManager1Lab_623E1838, *CEcoMemoryManager1Lab_623E1838Ptr;

/* Инициализация экземпляра */
int16_t ECOCALLMETHOD initCEcoMemoryManager1Lab_623E1838(void* me, void* pIUnkSystem);
/* Создание экземпляра */
int16_t ECOCALLMETHOD createCEcoMemoryManager1Lab_623E1838(void* pIUnkSystem, void* pIUnkOuter, void** ppIMemMgr);
/* Удаление */
void ECOCALLMETHOD deleteCEcoMemoryManager1Lab_623E1838(/* in */ IEcoMemoryManager1Ptr_t pIMemMgr);

#endif /* __C_ECO_MEMORY_MANAGER_1_LAB_H__ */
