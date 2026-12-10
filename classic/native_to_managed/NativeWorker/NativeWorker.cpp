#include "NativeWorker.h"

#include <print>

#ifdef _MANAGED
#error NativeWorker.cpp must be compiled without CLR support
#endif

extern "C" NATIVEWORKER_API int __stdcall NativeComputation(int value)
{
    std::println("NativeWorker: native computation called with PInvoke stub.");
    return value * 17 - 4;
}

void NativeWorker::SetCallback(managed_function_t callback)
{
    _callback = callback;
    std::println("NativeWorker: callback set to {0}.", reinterpret_cast<void*>(callback));
}

void NativeWorker::Run()
{
    if (_callback != nullptr) {
        std::println("NativeWorker: invoking callback.");
        _callback(42);
    }
}
