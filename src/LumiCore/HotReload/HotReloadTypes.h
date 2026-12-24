#pragma once


#ifdef _WIN32
#include <windows.h>

#define LUMI_API extern "C" __declspec(dllexport)
#ifdef LUMI_CORE_EXPORTS
#define LUMI_CORE_API __declspec(dllexport)
#else
#define LUMI_CORE_API __declspec(dllimport)
#endif

#define LUMI_LIB_HANDLER HMODULE
#define LUMI_LOAD_LIB(filePath) LoadLibraryA(filePath)
#define LUMI_UNLOAD_LIB(handler) (FreeLibrary(handler) == 0)
#define LUMI_LIB_FUNCTIONS(handle, functionName) GetProcAddress(handle, functionName)
#define LUMI_LIB_ERROR GetLastError()

#ifdef EDITOR_ENABLED
inline constexpr const char* dllPath = "LumiGame_Compiled.dll";
inline constexpr const char* dllTempPath = "LumiGame_Temp.dll";
#else
inline constexpr const char* dllPath = "LumiGame.dll";
inline constexpr const char* dllTempPath = "LumiGame.dll";

#endif

#else
#include <dlfcn.h>
// The __attribute__((visibility("default"))) is an attribute tag for putting the function vissable when using a
// compiler flag to hidden in a shared library. As in a shared library with the tag `-fvissability=hidden` would reduce
// the file size. This tag makes so that this function would still be public
//
// The `extern "C"` will demangle the function name, and compile the function in C. As in Cpp the function names gets
// mangeld as cpp uses function overloading. This tag tells the compiler that we don't want to mangle the function name,
// so that in our linker stage we can easily find the function name by string.
#define LUMI_API extern "C" __attribute__((visibility("default")))
#define LUMI_CORE_API __attribute__((visibility("default")))

#define LUMI_LIB_HANDLER void*
#define LUMI_LOAD_LIB(filePath) dlopen(filePath, RTLD_NOW)
#define LUMI_UNLOAD_LIB(handler) dlclose(handler) == 0
#define LUMI_LIB_FUNCTIONS(handle, functionName) dlsym(handle, functionName)
#define LUMI_LIB_ERROR dlerror()
// After we have finished writing and linked the LumiGame dll file we are renaming the finished file and to add the
// endfix on the filename `_Compiled`. This is because else we sometimes, more than often, get an error when we try to
// reload it during runtime as the file had not finished writing to disk and we where faster to try and re link the dll
// file. This was a way for us to really know if the file has finished writing.

#ifdef EDITOR_ENABLED
inline constexpr const char* dllPath = "./libLumiGame_Compiled.so";
inline constexpr const char* dllTempPath = "./libLumiGame_Temp.so";
#else
inline constexpr const char* dllPath = "./libLumiGame.so";
inline constexpr const char* dllTempPath = "./libLumiGame.so";
#endif

#endif


