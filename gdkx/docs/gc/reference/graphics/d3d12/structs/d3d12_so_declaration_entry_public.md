---
author: sdgmiller
title: "D3D12_SO_DECLARATION_ENTRY"
description: "Describes a vertex element in a vertex buffer in an output slot."
kindex: D3D12_SO_DECLARATION_ENTRY
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_so_declaration_entry.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_SO_DECLARATION_ENTRY


Describes a vertex element in a vertex buffer in an output slot.



## Syntax

```cpp
typedef struct D3D12_SO_DECLARATION_ENTRY
{
    UINT Stream;
    LPCSTR SemanticName;
    UINT SemanticIndex;
    BYTE StartComponent;
    BYTE ComponentCount;
    BYTE OutputSlot;
} D3D12_SO_DECLARATION_ENTRY
```

### Members
*Stream*  
Type: UINT

Zero-based, stream number.


*SemanticName*  
Type: LPCSTR

Type of output element; possible values include: <b>"POSITION"</b>, <b>"NORMAL"</b>, or <b>"TEXCOORD0"</b>.
Note that if <b>SemanticName</b> is <b>NULL</b> then
<b>ComponentCount</b> can be greater than 4 and the described entry will be a gap in the stream out where no data will be written.


*SemanticIndex*  
Type: UINT

Output element's zero-based index. Use, for example, if you have more than one texture coordinate stored in each vertex.


*StartComponent*  
Type: BYTE

The component of the entry to begin writing out to. Valid values are 0 to 3. For example, if you only wish to output to the y and z components
of a position, <b>StartComponent</b> is 1 and <b>ComponentCount</b> is 2.


*ComponentCount*  
Type: BYTE

The number of components of the entry to write out to. Valid values are 1 to 4. For example, if you only wish to output to the y and z components
of a position, <b>StartComponent</b> is 1 and <b>ComponentCount</b> is 2.  Note that if <b>SemanticName</b> is <b>NULL</b> then
<b>ComponentCount</b> can be greater than 4 and the described entry will be a gap in the stream out where no data will be written.


*OutputSlot*  
Type: BYTE

The associated stream output buffer that is bound to the pipeline.
The valid range for <b>OutputSlot</b> is 0 to 3.


## Remarks

Specify an array of <b>D3D12_SO_DECLARATION_ENTRY</b> structures in the <b>pSODeclaration</b> member of a [D3D12_STREAM_OUTPUT_DESC](./d3d12_stream_output_desc_public.md) structure.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)

