#include "ACOMTest.h"

bool_t SameEcoObject(IEcoUnknown* left, IEcoUnknown* right) {
    IEcoUnknown* a = 0;
    IEcoUnknown* b = 0;
    bool_t same = left && right &&
        !left->pVTbl->QueryInterface(left, &IID_IEcoUnknown, (void**)&a) &&
        !right->pVTbl->QueryInterface(right, &IID_IEcoUnknown, (void**)&b) && a && a == b;
    if (b) b->pVTbl->Release(b);
    if (a) a->pVTbl->Release(a);
    return same;
}

/* Из каждого интерфейса доступны все IID объекта с единым IEcoUnknown. */
static bool_t checkInterfaces(IEcoUnknown* object, const UGUID** ids, uint32_t count, const UGUID* unsupported) {
    bool_t ok = 1;
    for (uint32_t i = 0; i < count; ++i) {
        IEcoUnknown* from = 0;
        if (object->pVTbl->QueryInterface(object, ids[i], (void**)&from) || !from) return 0;
        for (uint32_t j = 0; j < count; ++j) {
            IEcoUnknown* to = 0;
            int16_t rc = from->pVTbl->QueryInterface(from, ids[j], (void**)&to);
            ok = !rc && SameEcoObject(object, to) && ok;
            if (to) to->pVTbl->Release(to);
        }
        void* output = from;
        int16_t rc = from->pVTbl->QueryInterface(from, unsupported, &output);
        ok = rc == ERR_ECO_NOINTERFACE && !output && ok;
        if (!rc && output) ((IEcoUnknown*)output)->pVTbl->Release(output);
        output = from;
        ok = from->pVTbl->QueryInterface(from, 0, &output) == ERR_ECO_POINTER && !output && ok;
        ok = from->pVTbl->QueryInterface(from, ids[i], 0) == ERR_ECO_POINTER && ok;
        from->pVTbl->Release(from);
    }
    return ok;
}

/* При отказе фабрика возвращает код ошибки и обнуляет выходной указатель. */
static bool_t allocFails(IEcoComponentFactory* f, IEcoUnknown* system, IEcoUnknown* outer,
                         const UGUID* iid, int16_t expected) {
    IEcoUnknown* out = system;
    int16_t rc = f->pVTbl->Alloc(f, system, outer, iid, (void**)&out);
    if (!rc && out) out->pVTbl->Release(out);
    return rc == expected && !out;
}

bool_t TestACOM(IEcoInterfaceBus1* bus, IEcoMemoryManager1* mgr, IEcoComponentFactory* factory) {
    const UGUID* componentIds[] = {&IID_IEcoUnknown, &IID_IEcoMemoryManager1, &IID_IEcoMemoryAllocator1};
    const UGUID* factoryIds[] = {&IID_IEcoUnknown, &IID_IEcoComponentFactory};
    IEcoUnknown* system = (IEcoUnknown*)bus;
    IEcoUnknown* component = (IEcoUnknown*)mgr;
    uint32_t mgrRefs = mgr->pVTbl->AddRef(mgr);
    uint32_t factoryRefs = factory->pVTbl->AddRef(factory);

    bool_t ok = checkInterfaces(component, componentIds, 3, &IID_IEcoInterfaceBus1) &&
                checkInterfaces((IEcoUnknown*)factory, factoryIds, 2, &IID_IEcoMemoryManager1);
    for (uint32_t i = 0; i < 3; ++i) {
        if (!allocFails(factory, system, component, componentIds[i], ERR_ECO_NOAGGREGATION)) ok = 0;
    }
    ok = ok && allocFails(factory, system, 0, &IID_IEcoInterfaceBus1, ERR_ECO_NOINTERFACE) &&
         allocFails(factory, system, 0, 0, ERR_ECO_POINTER) &&
         factory->pVTbl->Alloc(factory, system, 0, &IID_IEcoUnknown, 0) == ERR_ECO_POINTER;

    uint32_t remainingFactory = factory->pVTbl->Release(factory);
    uint32_t remainingManager = mgr->pVTbl->Release(mgr);
    return ok && remainingFactory == factoryRefs - 1 && remainingManager == mgrRefs - 1;
}
