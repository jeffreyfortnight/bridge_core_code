---
author: aablackm
title: "Using DXC"
description: "How to use DXC and dxcompiler.dll."
kindex: Shader Compiler, Using DXC and dxcompiler.dll
ms.author: mdougher
ms.topic: article
edited: 01/09/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# Using DXC.exe and the dxcompiler .dll interface

DXC supports a command-line interface (dxc.exe) and a .dll interface (dxcompiler.dll, dxcompiler.lib, dxcapi.h, and d3d12shader.h). 


*  [Compiler Binaires](#binaries)  
*  [DXC Command-line Interface](#commandline)  
*  [Shader Hash](#shaderhash)  
*  [Reflection](#reflection)        
*  [PDBs](#PDBs)  
*  [DXCompiler DLL Interface](#dllinterface)
*  [Using Custom Allocators](#usingcustomallocators)
*  [Xbox DLL Interface Extensions](#usinginterfacexbox)


<a id="binaries"></a>
## Compiler Binaires  
For Windows, the latest compiler binaries can be downloaded from GitHub. We recommend always updating to the [latest release](https://github.com/microsoft/DirectXShaderCompiler/releases).  
For Xbox, the binaries are installed with the Microsoft Game Development Kit (GDK) and are versioned to each release. Note that for the .dlls and headers, an "_x" naming convention is used for Xbox One, and an "_xs" naming convention is used for Xbox Series X&#124;S. 

Windows
```
dxc_<version>\dxc.exe
dxc_<version>\dxcompiler.dll
dxc_<version>\dxcapi.h
dxc_<version>\d3d12shader.h
dxc_<version>\dxcompiler.lib
```
   
Xbox One PC tooling
```
Microsoft GDK\<Version>\GXDK\bin\XboxOne\dxc.exe
Microsoft GDK\<Version>\GXDK\bin\XboxOne\dxcompiler_x.dll
Microsoft GDK\<Version>\GXDK\toolKit\Include\XboxOne\dxcapi_x.h
Microsoft GDK\<Version>\GXDK\toolKit\Include\XboxOne\d3d12shader_x.h
Microsoft GDK\<Version>\GXDK\toolKit\lib\amd64\XboxOne\dxcompiler_x.lib
```

Xbox One console runtime
```
Microsoft GDK\<Version>\GXDK\gameKit\Include\XboxOne\dxcapi_x.h
Microsoft GDK\<Version>\GXDK\gameKit\Include\XboxOne\d3d12shader_x.h
Microsoft GDK\<Version>\GXDK\gameKit\lib\amd64\XboxOne\dxcompiler_x.lib
```

Xbox Series X&#124;S PC tooling
```
Microsoft GDK\<Version>\GXDK\bin\Scarlett\dxc.exe
Microsoft GDK\<Version>\GXDK\bin\Scarlett\dxcompiler_xs.dll
Microsoft GDK\<Version>\GXDK\toolKit\Include\Scarlett\dxcapi_xs.h
Microsoft GDK\<Version>\GXDK\toolKit\Include\Scarlett\d3d12shader_xs.h
Microsoft GDK\<Version>\GXDK\toolKit\lib\amd64\Scarlett\dxcompiler_xs.lib
```

Xbox Series X&#124;S console runtime
```
Microsoft GDK\<Version>\GXDK\gameKit\Include\Scarlett\dxcapi_xs.h
Microsoft GDK\<Version>\GXDK\gameKit\Include\Scarlett\d3d12shader_xs.h
Microsoft GDK\<Version>\GXDK\gameKit\lib\amd64\Scarlett\dxcompiler_xs.lib
```

> [!NOTE]
> Using a compiler that's designed and tested for a specific platform to compile shaders for another platform isn't supported.

<a id="commandline"></a>
## DXC Command-line Interface

A complete list of command-line flags is obtained by running `dxc.exe -?`. If you're familiar with FXC, many of the command-line arguments are the same. Following are some common flags.

```
-D <value>              Define macro.
-E <value>              Entry point name.
-Fd <file>              Write debug information to the specified file or directory; trail \ to autogenerate.
-Fo <file>              Output object file.
-Gec                    Enable backward compatibility mode.
-HV <value>             HLSL version (2016, 2017, 2018). Default is 2018.
-Od                     Disable optimizations.
-T <profile>            Set target profile.
    <profile>: ps_6_0, ps_6_1, ps_6_2, ps_6_3, ps_6_4,
                vs_6_0, vs_6_1, vs_6_2, vs_6_3, vs_6_4,
                cs_6_0, cs_6_1, cs_6_2, cs_6_3, cs_6_4,
                gs_6_0, gs_6_1, gs_6_2, gs_6_3, gs_6_4,
                ds_6_0, ds_6_1, ds_6_2, ds_6_3, ds_6_4,
                hs_6_0, hs_6_1, hs_6_2, hs_6_3, hs_6_4,
                lib_6_3, lib_6_4
-Vd                     Disable validation.
-Zi                     Enable debug information.
-Zpc                    Pack matrices in column-major order.
-Zpr                    Pack matrices in row-major order.
  ```

> [!NOTE]
> DXC has been updated to no longer embed .pdb (program database/debug information) by default in the shader. By default, .pdbs are external.

`dxc.exe -?` will also report which variant of the compiler it is. "HLSL Compiler for Windows," "HLSL Compiler for Xbox One," or "HLSL Compiler for Xbox Series X&#124;S."

Following is an example of using the command-line interface.

```
dxc -E main -T ps_6_0 -Fo myshader.bin -Zi -Fd myshader.pdb -D MYDEFINE=1 myshader.hlsl
```

In this example, myshader.hlsl is compiled to a shader model 6.0 pixel shader. The compiled shader is written to myshader.bin as specified by the `-Fo` flag. Debug information is enabled with the `-Zi` flag, and the .pdb is written out to myshader.pdb with the `-Fd` flag. If you would prefer that the compiler automatically generate a .pdb name, you can supply `.\` as the `-Fd` argument. Again, the debug information in the PDB isn't embedded in the shader. Furthermore, on Xbox, a root signature must be supplied to precompile the shader.

<a id="shaderhash"></a>
## Shader hash


The hash for the shader can be saved to file by using the `-Fsh` command-line flag. Through the .dll interface, it's always available by using `IDxcResult::GetOutput`.  

On Windows, the shader DXIL is hashed to determine the value.  

On Xbox, the hash is based off the type of compilation requested.  
* If precompilation is disabled, the hash is of the shader DXIL.
* If precompilation is enabled, the hash is of the precompiled shader.  

> [!NOTE]
> For precompiled shaders, the hash will be different if DXIL is stripped or not because shaders that include DXIL support runtime compilation (if needed), but shaders with stripped DXIL don't.

<a id="reflection"></a>
## Reflection


By default, reflection data is stored in the shader. The `-Qstrip_reflect` flag can be used to remove it.  
The flag `-Fre` can now be used to save your reflection data out to a separate file, and the file is saved even if `-Qstrip_reflect` is used. Similarly, `IDxcResult::GetOutput` can be used to get the separate reflection blob, even if `-Qstrip_reflect` is used. `IDxcUtils::CreateReflection` can create a reflection interface from these separate reflection blobs.

<a id="PDBs"></a>
## PDBs

When your shader is compiled, the .pdb filename (supplied with the `-Fd` option) and a hash of the shader is stored in the shader. PIX uses this information to find the shader .pdb.  

On Xbox, if you're serializing your shaders, only the shader hash is kept. In this case, it's best to use the `-Fd .\` option to use the shader hash as the .pdb name so that PIX can easily find your pdb. If for some reason you need to load a .pdb with a different name, you can manually load the .pdb in PIX. 

### Slim .pdbs
A new compilation flag, "-Zs" creates a new type of .pdb that is far smaller than traditional .pdbs and decreases compilation time when .pdbs are generated.  These "slim" .pdbs contain
only the source code and compilation arguments used to generate the shader.  PIX will generate the additional debug information required "on demand" when the shader is debugged.
 
Note that full .pdbs (which contain everything a slim .pdb does plus the full debug information used by the debugger) are still supported with the "-Zi" flag.
 
### A note on compiler versioning.
When a .pdb is generated, the version of the compiler is stored in the .pdb so that PIX can know which compiler was use to originally compiler the shader.  PIX will report if the current compiler associated with PIX does not match the one used to generate the shader and the matching compiler can be supplied if desired.
 
### New pdb interface.
A new interface call IDxcPdbUtils was introduced in dxcapi.h.  This interface allows you to inspect the source, compilation arguments, compiler version, and hash as well as allows you to recompile the shader from the pdb if desired.

### .pdbs for Ray Tracing (preview)
Limited .pdb support for ray tracing is now enabled.  To use the feature, compile ray tracing libraries using the -Zi -Qembed_debug flag.  For both PC side offline RTPSO creation and runtime RTPSO creation, use the new call ID3D12Device8::SetCompileTimeShaderPdbPathX to specify the PDB location. If this path is set, the driver stores a .pdb file that is associated with each RTPSO. PIX can then load and use the generated .pdbs.  

Alternatively, slim ray tracing .pdbs may instead be generated and saved to individual .pdb files instead of embedded in the shaders using the -Zs -Fd flag.  Usage of the ID3D12Device8::SetCompileTimeShaderPdbPathX API is still required for creation of the ray tracing state object .pdb at this time.  PIX will be able to use the multiple library .pdbs for the RTPSO to show all the shader source code.  For more information, please see the [Shader PDBs in PIX](../pix/gpu/pix-shader-pdbs.md) documentation for details.

<a id="dllinterface"></a>
## DXCompiler DLL Interface


The following information applies to the Windows, Xbox One, and Xbox Series X&#124;S compiler variants. We will omit any mention of "_x" and "_xs" if they're not required, but the information still applies to all three platforms.

To use the .dll interface, include dxcapi.h and d3d12shader.h and link to the dxcompiler.lib library or load dxcompiler.dll directly.  

> [!NOTE]
> Manually loading and unloading other .dlls required by the compiler isn't supported. We recommend that you leave the .dll loaded for the life of our program instead of loading and unloading it for each shader compilation.

After the compiler .dll is loaded, you call `DxcCreateInstance` to create the various compiler interfaces.

> [!NOTE]
> The call to `DxcCreateInstance` is thread-safe, but objects created by `DxcCreateInstance` aren't thread-safe. Compiler objects should be created and then used on the same thread.

<a id="crossplat"></a>
### Cross-platform compilation

If you choose to create one executable that compiles for multiple platforms, you can't link with any of the dxcompiler libraries. You'll need to load the separate .dlls directly and get the process address for each's `DxcCreateInstance` function. Objects created for one compiler platform target can't be used in any way with an object created for another compiler platform target. The "_xs" headers can be used, but not all functionality is fully supported on all three platforms. Also, care must be taken to make sure that .dlls loaded by dxcompiler.dll are handled correctly.

```cpp
SetDefaultDllDirectories(LOAD_LIBRARY_SEARCH_DEFAULT_DIRS);

const WCHAR* szWindowCompilerPath =   L"C:\\LatestDxcCompiler";
const WCHAR* szXboxCompilerPath =     L"C:\\Program Files (x86)\\Microsoft GDK\\191100\\GXDK\\bin\\XboxOne";
const WCHAR* szScarlettCompilerPath = L"C:\\Program Files (x86)\\Microsoft GDK\\191100\\GXDK\\bin\\Scarlett";

// Make sure .dll dependencies are handled correctly.
AddDllDirectory(szWindowCompilerPath);
AddDllDirectory(szXboxCompilerPath);
AddDllDirectory(szScarlettCompilerPath);

// Load the .dlls.
HMODULE hModuleDxcWindows = LoadLibraryEx(L"dxcompiler.dll", NULL, 0);
HMODULE hModuleDxcXbox = LoadLibraryEx(L"dxcompiler_x.dll", NULL, 0);
HMODULE hModuleDxcScarlett = LoadLibraryEx(L"dxcompiler_xs.dll", NULL, 0);

// Get the create interface functions for each platform.
decltype(&DxcCreateInstance) m_pfnDxcCreateInstanceWindows = (decltype(&DxcCreateInstance))GetProcAddress(hModuleDxcWindows, "DxcCreateInstance");
decltype(&DxcCreateInstance) m_pfnDxcCreateInstanceXbox = (decltype(&DxcCreateInstance))GetProcAddress(hModuleDxcXbox, "DxcCreateInstance");
decltype(&DxcCreateInstance) m_pfnDxcCreateInstanceScarlett = (decltype(&DxcCreateInstance))GetProcAddress(hModuleDxcScarlett, "DxcCreateInstance");
```

<a id="usinginterface"></a>
### Using the Compiler Interface


We recommend that you use the latest `IDxcCompiler3` interface to take advantage of the latest functionality, including the ability to specify more arguments. For example, just like on the command line, named blobs, and direct access to the shader hash. If you're porting from `IDxcCompiler2`, you can use `IDxcUtils::BuildArguments` if you prefer an interface that's similar to `IDxcCompiler::Compile` or `IDxcCompiler2::CompileWithDebug`.

While the IDxcCompiler3::Compile interface resembles the command line interface, arguments are passed as individual strings. Also, quotes used to group arguments with spaces into one argument for the command line can be omitted and escape sequences required for special command line characters are not needed.

<table>
<tr> <th>Command Line</th> <th>Incorrect IDxcCompiler3::Compile arg string</th> <th>Correct IDxcCompiler3::Compile arg string</th> </tr>
<tr> <th>-E main</th> <th>L"-E main"</th> <th>L"-E", L"main"</th></tr>
<tr> <th>-Fd "my filename with spaces.pdb"</th> <th>L"-Fd", L"\"my filename with spaces.pdb\""</th> <th>L"-Fd", L"my filename with spaces.pdb" </th></tr>
<tr> <th>this^&that"</th> <th>L"this^&that"</th> <th>L"this&that"</th></tr>
<tr> <th>-D MY_CONSTANT=2.2</th> <th>L"-D MY_CONSTANT=2.2"</th> <th>L"-D", L"MY_CONSTANT=2.2"</th></tr>
<tr> <th>-D "MY_CODE= 2 + 2"</th> <th>L"-D \"MY_CODE= 2 + 2\""</th> <th>L"-D", L"MY_CODE= 2 + 2"</th></tr>
<tr> <th>-D __XBOX_DX12_ROOT_SIGNATURE="\"CBV(b0), CBV(b1)\""</th> <th>L"-D __XBOX_DX12_ROOT_SIGNATURE=\"CBV(b0), CBV(b1)\""</th> <th>L"-D", L"__XBOX_DX12_ROOT_SIGNATURE=\"CBV(b0), CBV(b1)\""</th></tr>
</table>


The following example code uses the interface to compile myshader.hlsl while generating a .pdb. The general flow is to call `IDxcCompiler3::Compile`, and then investigate `IDxcResult` for the error buffer, compiled shader, .pdb, and shader hash.

> [!NOTE]
> The .pdb name must be sent in to the `Compile` function by using the `-Fd` argument. Just like on the command line, `-Fd .\` can be used to have the compiler autogenerate the PDB name. If the PDB name is autogenerated, you must use this name to save your .pdb file to so that PIX can find it.

In the following example, common error checking has been omitted for brevity.

```cpp
#include <atlbase.h>        // Common COM helpers.
#include <dxcapi_x.h>       // Be sure to link with dxcompiler_x.lib.
#include <d3d12shader_x.h>  // Shader reflection.

int main()
{
    // 
    // Create compiler and utils.
    //
    CComPtr<IDxcUtils> pUtils;
    CComPtr<IDxcCompiler3> pCompiler;
    DxcCreateInstance(CLSID_DxcUtils, IID_PPV_ARGS(&pUtils));
    DxcCreateInstance(CLSID_DxcCompiler, IID_PPV_ARGS(&pCompiler));

    //
    // Create default include handler. (You can create your own...)
    //
    CComPtr<IDxcIncludeHandler> pIncludeHandler;
    pUtils->CreateDefaultIncludeHandler(&pIncludeHandler);


    //
    // COMMAND LINE: dxc myshader.hlsl -E main -T ps_6_0 -Zs -D MYDEFINE=1 -Fo myshader.bin -Fd myshader.pdb -D __XBOX_STRIP_DXIL -Qstrip_reflect
    //
   LPCWSTR pszArgs[] =
    {
        L"myshader.hlsl",            // Optional shader source file name for error reporting and for PIX shader source view.  
        L"-E", L"main",              // Entry point.
        L"-T", L"ps_6_0",            // Target.
        L"-Zs",                      // Enable smaller debug information.
        L"-D", L"MYDEFINE=1",        // A single define.
        L"-Fo", L"myshader.bin",     // Optional. Stored in the pdb. 
        L"-Fd", L"myshader.pdb",     // The file name of the pdb. This must either be supplied or the autogenerated file name must be used.
        L"-D", L"__XBOX_STRIP_DXIL", // Strip DXIL.
        L"-Qstrip_reflect",          // Strip reflection into a separate blob. 
    };


    //
    // Open source file.  
    //
    CComPtr<IDxcBlobEncoding> pSource = nullptr;
    pUtils->LoadFile(L"myshader.hlsl", nullptr, &pSource);
    DxcBuffer Source;
    Source.Ptr = pSource->GetBufferPointer();
    Source.Size = pSource->GetBufferSize();
    Source.Encoding = DXC_CP_ACP; // Assume BOM says UTF8 or UTF16 or this is ANSI text.


    //
    // Compile it with specified arguments.
    //
    CComPtr<IDxcResult> pResults;
    pCompiler->Compile(
        &Source,                // Source buffer.
        pszArgs,                // Array of pointers to arguments.
        _countof(pszArgs),      // Number of arguments.
        pIncludeHandler,        // User-provided interface to handle #include directives (optional).
        IID_PPV_ARGS(&pResults) // Compiler output status, buffer, and errors.
    );

    //
    // Print errors if present.
    //
    CComPtr<IDxcBlobUtf8> pErrors = nullptr;
    pResults->GetOutput(DXC_OUT_ERRORS, IID_PPV_ARGS(&pErrors), nullptr);
    // Note that d3dcompiler would return null if no errors or warnings are present.  
    // IDxcCompiler3::Compile will always return an error buffer, but its length will be zero if there are no warnings or errors.
    if (pErrors != nullptr && pErrors->GetStringLength() != 0)
        wprintf(L"Warnings and Errors:\n%S\n", pErrors->GetStringPointer());

    //
    // Quit if the compilation failed.
    //
    HRESULT hrStatus;
    pResults->GetStatus(&hrStatus);
    if (FAILED(hrStatus))
    {
        wprintf(L"Compilation Failed\n");
        return 1;
    }

    //
    // Save shader binary.
    //
    CComPtr<IDxcBlob> pShader = nullptr;
    CComPtr<IDxcBlobUtf16> pShaderName = nullptr;
    pResults->GetOutput(DXC_OUT_OBJECT, IID_PPV_ARGS(&pShader), &pShaderName);
    if (pShader != nullptr)
    {
        FILE* fp = NULL;

        _wfopen_s(&fp, pShaderName->GetStringPointer(), L"wb");
        fwrite(pShader->GetBufferPointer(), pShader->GetBufferSize(), 1, fp);
        fclose(fp);
    }

    //
    // Save pdb.
    //
    CComPtr<IDxcBlob> pPDB = nullptr;
    CComPtr<IDxcBlobUtf16> pPDBName = nullptr;
    pResults->GetOutput(DXC_OUT_PDB, IID_PPV_ARGS(&pPDB), &pPDBName);
    {
        FILE* fp = NULL;

        // Note that if you don't specify -Fd, a pdb name will be automatically generated. Use this file name to save the pdb so that PIX can find it quickly.
        _wfopen_s(&fp, pPDBName->GetStringPointer(), L"wb");
        fwrite(pPDB->GetBufferPointer(), pPDB->GetBufferSize(), 1, fp);
        fclose(fp);
    }

    //
    // Print hash.
    //
    CComPtr<IDxcBlob> pHash = nullptr;
    pResults->GetOutput(DXC_OUT_SHADER_HASH, IID_PPV_ARGS(&pHash), nullptr);
    if (pHash != nullptr)
    {
        wprintf(L"Hash: ");
        DxcShaderHash* pHashBuf = (DxcShaderHash*)pHash->GetBufferPointer();
        for (int i = 0; i < _countof(pHashBuf->HashDigest); i++)
            wprintf(L"%x", pHashBuf->HashDigest[i]);
        wprintf(L"\n");
    }


    //
    // Get separate reflection.
    //
    CComPtr<IDxcBlob> pReflectionData;
    pResults->GetOutput(DXC_OUT_REFLECTION, IID_PPV_ARGS(&pReflectionData), nullptr);
    if (pReflectionData != nullptr)
    {
        // Optionally, save reflection blob for later here.

        // Create reflection interface.
        DxcBuffer ReflectionData;
        ReflectionData.Encoding = DXC_CP_ACP;
        ReflectionData.Ptr = pReflectionData->GetBufferPointer();
        ReflectionData.Size = pReflectionData->GetBufferSize();

        CComPtr< ID3D12ShaderReflection > pReflection;
        pUtils->CreateReflection(&ReflectionData, IID_PPV_ARGS(&pReflection));

        // Use reflection interface here.
        
    }

    return 0;
}
```

<a id="usingcustomallocators"></a>
### Using Custom Allocators
DxcCreateInstance2 is an entry point into dxcompiler which allows for the caller to provide an IMalloc implementation that will be used for all memory operations involving calls into that object. To provide a valid IMalloc implementation, the user must implement a QueryInterface method that correctly checks for supported interfaces or the compiler may crash.  Below is sample code for reference.

```cpp
HRESULT STDMETHODCALLTYPE MyAllocator::QueryInterface(REFIID iid, void** ppvObject) override
{
    if (ppvObject == nullptr)
    {
        return E_POINTER;
    }
    *ppvObject = nullptr;

    if (IsEqualIID(iid, IID_IMalloc) || IsEqualIID(iid, IID_IUnknown)) {
        *ppvObject = reinterpret_cast<void*>(this);
        AddRef();
        return S_OK;
    }

    return E_NOINTERFACE;
}

```

<a id="usinginterfacexbox"></a>
### Xbox DLL Interface Extensions

After precompiling a shader using the dxcompiler interface, specific shader statistics can be queried on Xbox.  Below is example code (error checking omitted for brevity).

```cpp
void PrintXboxShaderStats(IDxcBlob* pProgram)
{
    // load shader into Xbox container
    CComPtr<IDxcXboxContainer> pContainer;
    DxcCreateInstance(CLSID_DxcXboxContainer, __uuidof(IDxcXboxContainer), (void **)&pContainer);
    pContainer->Load(pProgram);

    // get hardware stage count
    UINT32 Count = 0;
    pContainer->GetNumShaders(&Count);

    for (UINT32 i = 0; i < Count; i++)
    {
        // get hardware shader stage interface
        CComPtr<IDxcXboxHwShader> hwShader;
        pContainer->GetShader(i, __uuidof(IDxcXboxHwShader), (void **)&hwShader);

        // get hardware stage name
        CComPtr<IDxcBlobUtf8> pStageName;
        hwShader->GetStageName(&pStageName);
        const char* szStageName = pStageName->GetStringPointer();

        // get hardware stage stats
        CComPtr<IDxcBlob> pStats;
        hwShader->GetShaderStats(DxcXboxShaderStatsClass::V1, 0, &pStats);
        DxcXboxShaderStaticsV1 stats;
        memcpy(&stats, pStats->GetBufferPointer(), sizeof(stats));

        // print stats
        printf("State Name: %s\n", szStageName);
        printf("NumVGPRs: %u\n", (UINT)stats.NumVGPR);
        printf("NumSGPRs: %u\n", (UINT)stats.NumSGPR);
        printf("WaveSize: %u\n", (UINT)stats.WaveSize);
        printf("Occupancy: %u\n", (UINT)stats.Occupancy);
        printf("ThreadGroupWaveCount: %u\n", (UINT)stats.ThreadGroupWaveCount);
        printf("LDSSizeInBytes: %u\n", (UINT)stats.LDSSizeInBytes);
        printf("PerLaneScratchSizeInBytes %u\n", (UINT)stats.PerLaneScratchSizeInBytes);
    }
}
```

## See also  
[Shader Compiler](./shader-compiler.md)

