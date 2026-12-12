#ifndef ECO_LAB_ACOM_TEST_H
#define ECO_LAB_ACOM_TEST_H

#include "IEcoInterfaceBus1.h"
#include "IEcoMemoryManager1.h"

bool_t SameEcoObject(IEcoUnknown* left, IEcoUnknown* right);
bool_t TestACOM(IEcoInterfaceBus1* bus, IEcoMemoryManager1* mgr, IEcoComponentFactory* factory);

#endif
