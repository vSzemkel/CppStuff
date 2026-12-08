Console.WriteLine("Host creating managed bridge...");
using var bridge = new ManagedBridge();
Console.WriteLine("Host starts managed bridge.");
bridge.Run();
Console.WriteLine("Host terminates.");
