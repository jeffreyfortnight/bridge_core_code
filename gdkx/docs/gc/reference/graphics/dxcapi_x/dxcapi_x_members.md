---
author: sdgmiller
title: "dxcapi"
description: "API entry points and interfaces for of dxcompiler_x*.dll"
kindex: dxcapi
ms.author: hanbyang
ms.topic: conceptual
edited: 05/12/2023
ms.date: '08/01/2022'
permissioned-type: secret
---

# dxcapi  



  
## Interfaces  
  
| Interface | Description |  
| --- | --- |  
| [IDxcXboxBackendDebugInfo](./interfaces/IDxcXboxBackendDebugInfo/idxcxboxbackenddebuginfo.md) | Interface for querying Xbox hardware specific debug info from DXIL. |  
| [IDxcXboxContainer](./interfaces/IDxcXboxContainer/idxcxboxcontainer.md) | Interface used to query hardware shaders from DXIL containers. |  
| [IDxcXboxHwShader](./interfaces/IDxcXboxHwShader/idxcxboxhwshader.md) | Interface used to query data from a precompiled hardware shader stage. |  
| [IDxcXboxShaderStats](./interfaces/IDxcXboxShaderStats/idxcxboxshaderstats.md) | (Deprecated) Interface used to query shader stats from precompiled shaders. |  
| [IXdxrPdbRecompiler](./interfaces/IXdxrPdbRecompiler/ixdxrpdbrecompiler.md) | Interface to recompile a XDXR PDB |  
  
## Structures  
  
| Structure | Description |  
| --- | --- |  
| [DxcXboxShaderStaticsV1](./structs/dxcxboxshaderstaticsv1.md) | Struct representing shader statistics for a precompiled hardware shader stage. |  
| [DxcXboxShaderStaticsV2](./structs/dxcxboxshaderstaticsv2.md) | Struct representing extended shader statistics for a precompiled hardware shader stage on Xbox Series. |  
| [MemoryAccessStat](./structs/memoryaccessstat.md) | Struct representing information about memory instructions. |  
| [RawInstructionStats](./structs/rawinstructionstats.md) | A struct representing a tally on all types of instructions in the shader. |  
| [RawInstuctionStat](./structs/rawinstuctionstat.md) | A struct representing a tally for a type of instruction. |  
  
## Enumerations  
  
| Enumeration | Description |  
| --- | --- |  
| [DxcXboxShaderStatsClass](./enums/dxcxboxshaderstatsclass.md) | Version number of the DxcXboxShaderStatistics* structure queried from `IDxcXboxShaderStats::GetShaderStats`. |  
