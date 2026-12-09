#pragma once

using managed_function_t = void(__stdcall*)(int);

#ifdef NATIVEWORKER_EXPORTS
#define NATIVEWORKER_API __declspec(dllexport)
#else
#define NATIVEWORKER_API __declspec(dllimport)
#endif

class NATIVEWORKER_API NativeWorker
{
public:
    void SetCallback(managed_function_t callback);
    void Run();

private:
    managed_function_t _callback = nullptr;
};