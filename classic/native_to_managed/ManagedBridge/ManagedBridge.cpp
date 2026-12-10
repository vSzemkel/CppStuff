#include "NativeWorker.h"

using namespace System;
using namespace System::Runtime::InteropServices;

[UnmanagedFunctionPointer(CallingConvention::StdCall)]
public delegate void CompletionDelegate(int value);

public ref class ManagedBridge
{
  public:
    ManagedBridge()
    {
        // Prepare the managed delegate and keep a reference to it to prevent garbage collection
        CompletionDelegate^ callback = gcnew CompletionDelegate(this, &ManagedBridge::OnCompleted);
        _callbackHandle = GCHandle::Alloc(callback);
        IntPtr callbackPointer = Marshal::GetFunctionPointerForDelegate(callback);

        // Create the native worker and set the callback to managed delegate
        _worker = new NativeWorker();
        _worker->SetCallback(reinterpret_cast<managed_function_t>(callbackPointer.ToPointer()));
    }

    ~ManagedBridge()
    {
        this->!ManagedBridge();
    }

    void Run()
    {
        Console::WriteLine("Starting native worker.");
        _worker->Run();
    }

  private:
    [DllImport("NativeWorker.dll", EntryPoint = "NativeComputation", CallingConvention = CallingConvention::StdCall, ExactSpelling = true)]
    static int NativeComputation(int value);

    void OnCompleted(int value)
    {
        Console::WriteLine("ManagedBridge: received {0}", value);

        // Call the native computation function with InteropServices
        int result = NativeComputation(value);
        System::Diagnostics::Debug::Assert(result == 710);
    }

    !ManagedBridge()
    {
        if (_worker != nullptr) {
            _worker->SetCallback(nullptr);
            delete _worker;
            _worker = nullptr;
        }

        if (_callbackHandle.IsAllocated)
            _callbackHandle.Free();
    }

    NativeWorker* _worker = nullptr;
    GCHandle _callbackHandle;
};