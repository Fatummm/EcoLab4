/*
 * <кодировка символов>
 *   Cyrillic (UTF-8 with signature) - Codepage 65001
 * </кодировка символов>
 *
 * <сводка>
 *   CEcoMemoryManager1LabFactory
 * </сводка>
 *
 * <описание>
 *   Данный заголовок описывает реализацию фабрики для компонента
 * </описание>
 *
 * <автор>
 *   Copyright (c) 2018 Vladimir Bashev. All rights reserved.
 * </автор>
 *
 */

#include "CEcoMemoryManager1Lab.h"
#include "CEcoMemoryManager1LabFactory.h"

/*
 *
 * <сводка>
 *   Функция QueryInterface
 * </сводка>
 *
 * <описание>
 *   Функция возвращает указатель на интерфейс
 * </описание>
 *
 */
static int16_t ECOCALLMETHOD CEcoMemoryManager1Lab_623E1838Factory_QueryInterface(IEcoComponentFactory* me, const UGUID* riid, void** ppv) {
    if (!ppv) return ERR_ECO_POINTER;
    *ppv = 0;
    if (!me || !riid) return ERR_ECO_POINTER;
    if (!IsEqualUGUID(riid, &IID_IEcoUnknown) && !IsEqualUGUID(riid, &IID_IEcoComponentFactory)) {
        return ERR_ECO_NOINTERFACE;
    }
    me->pVTbl->AddRef(me);
    *ppv = me;
    return ERR_ECO_SUCCESS;
}

/*
 *
 * <сводка>
 *   Функция AddRef
 * </сводка>
 *
 * <описание>
 *   Функция увеличивает количество ссылок на интерфейс
 * </описание>
 *
 */
static uint32_t ECOCALLMETHOD CEcoMemoryManager1Lab_623E1838Factory_AddRef(/* in */ IEcoComponentFactory* me) {
    CEcoMemoryManager1Lab_623E1838Factory* pCMe = (CEcoMemoryManager1Lab_623E1838Factory*)me;

    if (me == 0 ) {
        return -1; /* ERR_ECO_POINTER */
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
 *   Функция уменьшает количество ссылок на интерфейс
 * </описание>
 *
 */
static uint32_t ECOCALLMETHOD CEcoMemoryManager1Lab_623E1838Factory_Release(/* in */ IEcoComponentFactory* me) {
    CEcoMemoryManager1Lab_623E1838Factory* pCMe = (CEcoMemoryManager1Lab_623E1838Factory*)me;

    if (me == 0 ) {
        return -1; /* ERR_ECO_POINTER */
    }

    return atomicdecrement_int32_t(&pCMe->m_cRef);
}

/*
 *
 * <сводка>
 *   Функция Init
 * </сводка>
 *
 * <описание>
 *   Функция инициализирует компонент с параметрами
 * </описание>
 *
 */
static int16_t ECOCALLMETHOD CEcoMemoryManager1Lab_623E1838Factory_Init(/* in */ struct IEcoComponentFactory* me, /* in */ struct IEcoUnknown *pIUnkSystem, /* in */ void* pv) {
    CEcoMemoryManager1Lab_623E1838Factory* pCMe = (CEcoMemoryManager1Lab_623E1838Factory*)me;
    if (!me || !pv) return ERR_ECO_POINTER;
    return pCMe->m_pInitInstance(pv, pIUnkSystem);
}

/*
 *
 * <сводка>
 *   Функция Alloc
 * </сводка>
 *
 * <описание>
 *   Функция создает компонент
 * </описание>
 *
 */
static int16_t ECOCALLMETHOD CEcoMemoryManager1Lab_623E1838Factory_Alloc(/* in */ struct IEcoComponentFactory* me, /* in */ struct IEcoUnknown *pISystem, /* in */ struct IEcoUnknown *pIUnknownOuter, /* in */ const UGUID* riid, /* out */ void** ppv) {
    CEcoMemoryManager1Lab_623E1838Factory* pCMe = (CEcoMemoryManager1Lab_623E1838Factory*)me;
    IEcoUnknown* pIUnk = 0;
    int16_t result;

    if (!ppv) return ERR_ECO_POINTER;
    *ppv = 0;
    if (!me || !riid) return ERR_ECO_POINTER;
    if (pIUnknownOuter) return ERR_ECO_NOAGGREGATION;

    /* Создание компонента */
    result = pCMe->m_pInstance(pISystem, pIUnknownOuter, (void**)&pIUnk);
    if (result != ERR_ECO_SUCCESS) return result;
    if (!pIUnk) return ERR_ECO_UNEXPECTED;

    /* Инициализация компонента */
    result = me->pVTbl->Init(me, pISystem, pIUnk);

    /* Получение указателя на интерфейс */
    if (result == ERR_ECO_SUCCESS) {
        result = pIUnk->pVTbl->QueryInterface(pIUnk, riid, ppv);
    }

    /* Уменьшение ссылки запрошенной Фабрикой компонентов */
    pIUnk->pVTbl->Release(pIUnk);

    return result;
}

/*
 *
 * <сводка>
 *   Функция get_Name
 * </сводка>
 *
 * <описание>
 *   Функция возвращает наименование компонента
 * </описание>
 *
 */
static char_t* ECOCALLMETHOD CEcoMemoryManager1Lab_623E1838Factory_get_Name(/* in */ struct IEcoComponentFactory* me) {
    CEcoMemoryManager1Lab_623E1838Factory* pCMe = (CEcoMemoryManager1Lab_623E1838Factory*)me;

    if (me == 0 ) {
        return 0; /* ERR_ECO_POINTER */
    }

    return pCMe->m_Name;
}

/*
 *
 * <сводка>
 *   Функция get_Version
 * </сводка>
 *
 * <описание>
 *   Функция возвращает версию компонента
 * </описание>
 *
 */
static char_t* ECOCALLMETHOD CEcoMemoryManager1Lab_623E1838Factory_get_Version(/* in */ struct IEcoComponentFactory* me) {
    CEcoMemoryManager1Lab_623E1838Factory* pCMe = (CEcoMemoryManager1Lab_623E1838Factory*)me;

    if (me == 0 ) {
        return 0; /* ERR_ECO_POINTER */
    }

    return pCMe->m_Version;
}

/*
 *
 * <сводка>
 *   Функция get_Manufacturer
 * </сводка>
 *
 * <описание>
 *   Функция возвращает наименование производителя компонента
 * </описание>
 *
 */
static char_t* ECOCALLMETHOD CEcoMemoryManager1Lab_623E1838Factory_get_Manufacturer(/* in */ struct IEcoComponentFactory* me) {
    CEcoMemoryManager1Lab_623E1838Factory* pCMe = (CEcoMemoryManager1Lab_623E1838Factory*)me;

    if (me == 0 ) {
        return 0; /* ERR_ECO_POINTER */
    }

    return pCMe->m_Manufacturer;
}

/* Create Virtual Table */
IEcoComponentFactoryVTbl g_x81589BFED0B84B1194524BEE623E1838FactoryVTbl = {
    CEcoMemoryManager1Lab_623E1838Factory_QueryInterface,
    CEcoMemoryManager1Lab_623E1838Factory_AddRef,
    CEcoMemoryManager1Lab_623E1838Factory_Release,
    CEcoMemoryManager1Lab_623E1838Factory_Alloc,
    CEcoMemoryManager1Lab_623E1838Factory_Init,
    CEcoMemoryManager1Lab_623E1838Factory_get_Name,
    CEcoMemoryManager1Lab_623E1838Factory_get_Version,
    CEcoMemoryManager1Lab_623E1838Factory_get_Manufacturer
};

/*
 *
 * <сводка>
 *   Функция Create
 * </сводка>
 *
 * <описание>
 *   Функция 
 * </описание>
 *
 */
CEcoMemoryManager1Lab_623E1838Factory g_x81589BFED0B84B1194524BEE623E1838Factory = {
    &g_x81589BFED0B84B1194524BEE623E1838FactoryVTbl,
    0,
    createCEcoMemoryManager1Lab_623E1838,
    initCEcoMemoryManager1Lab_623E1838,
    "EcoMemoryManager1Lab\0",
    "1.0.0.0\0",
    "CompanyName\0"
};

#ifdef ECO_DLL
ECO_EXPORT IEcoComponentFactory* ECOCALLMETHOD GetIEcoComponentFactoryPtr() {
    return (IEcoComponentFactory*)&g_x81589BFED0B84B1194524BEE623E1838Factory;
};
#elif ECO_LIB
IEcoComponentFactory* GetIEcoComponentFactoryPtr_81589BFED0B84B1194524BEE623E1838 = (IEcoComponentFactory*)&g_x81589BFED0B84B1194524BEE623E1838Factory;
#endif