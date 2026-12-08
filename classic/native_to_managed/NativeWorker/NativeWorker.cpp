#include "NativeWorker.h"

#include <print>

#ifdef _MANAGED
#error NativeWorker.cpp must be compiled without CLR support
#endif

void NativeWorker::SetCallback(managed_function_t callback)
{
    _callback = callback;
    std::println("NativeWorker: callback set to {0}", reinterpret_cast<void*>(callback));
}

void NativeWorker::Run()
{
    if (_callback != nullptr) {
        std::println("NativeWorker: invoking callback");
        _callback(42);
    }
}