---
author: sdgmiller
title: "ExecuteMetaCommand (Xbox Series consoles)"
description: "Records the execution (or invocation) of the specified meta command into a graphics command list."
kindex: ID3D12GraphicsCommandList4::ExecuteMetaCommand
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: f44f0efc2871deb1c4c244f1bd5b5b782360f48b
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12graphicscommandlist4-executemetacommand.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12GraphicsCommandList4::ExecuteMetaCommand (Xbox Series consoles)  


Records the execution (or invocation) of the specified meta command into a graphics command list.

Call [ID3D12GraphicsCommandList4::InitializeMetaCommand](../gc\reference\graphics\d3d12_x\interfaces\id3d12graphicscommandlist/id3d12graphicscommandlist.md) before executing a meta command. During invocation, you can specify overrides for values of any of the runtime parameters. You can execute multiple meta commands on the same graphics command list. And you can execute the same meta command multiple times on the same command list.

With a PIX capture taken with the use of meta commands, you can play that back on the same hardware configuration. But, by design, it's not portable to other GPUs.


## Syntax

```cpp
void ExecuteMetaCommand(
    ID3D12MetaCommand  pMetaCommand,
    const void  pExecutionParametersData,
    SIZE_T ExecutionParametersDataSizeInBytes
)
```

### Parameters
*pMetaCommand [in]*  
Type: ID3D12MetaCommand *

A pointer to an <b>ID3D12MetaCommand</b> representing the meta command to initialize.


*pExecutionParametersData [in, optional]*  
Type: const void *

An optional pointer to a constant structure containing the values of the parameters for executing the meta command.


*ExecutionParametersDataSizeInBytes [in]*  
Type: SIZE_T

A [SIZE_T](https://learn.microsoft.com/windows/desktop/WinProg/windows-data-types) containing the size of the structure pointed to by <i>pExecutionParametersData</i>, if set, otherwise 0.


### Return value
Type: void

If this method succeeds, it returns <b>S_OK</b>. Otherwise, it returns an <b>HRESULT</b> error code.


## Remarks

Your application is responsible for setting up the resources supplied to a meta command in the state required according to the meta command specification. The meta command definition specification defines the expected resource state for each parameter.
Your application is responsible for inserting unordered access view (UAV) barriers for input resources before the meta command's algorithm can consume them. You're also responsible for inserting the UAV barrier for the output resources when you intend to read them back.

During an algorithm invocation, the driver may insert as many UAV barriers to output resources as are needed to synchronize the output resource usage in the algorithm implementation. From your application's point of view, you should assume that all out and in/out resources are written to by the meta command, including scratch memory.

## Requirements

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles

## See Also

[ID3D12GraphicsCommandList4](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12GraphicsCommandList4/id3d12graphicscommandlist4.md)


