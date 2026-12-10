---
author: aablackm
title: "PIX Shader PDBs"
description: "Describes how to use PIX with shader PDBs."
kindex:
- PIX Shader PDBs
- Slim PDBs
- Shader Symbols
- Shader PDBs
- Serialized Pipeline State Object
- Serialized PSO
- Offline PSO
ms.author: jobrow
ms.topic: article
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: private
---

# Shader PDBs in PIX

PIX has the capability to load shader PDBs (symbols) to enable additional functionality. If any shaders have unresolved PDBs when you open a capture, PIX will prompt you for additional search paths to locate the PDBs. You can also access this control in the **Settings** view.

When viewing a shader in the **Pipeline** view or the **Debugger** view, if the PDB is not resolved, you can resolve it by opening the **Commands** panel from the toolbar at the top of the view.

## Loose Folder of PDBs and ZIP Archives of PDBs

PIX supports locating PDB files when organized into a folder as a collection of loose *.pdb files.  In addition, PIX also supports locating PDBs which are stored inside of a *.zip archive.

Using .zip archives to organize large quantities of PDBs can be advantageous depending upon your build system. Please see the PDB Best Practices section for more information.

## PDB Best Practices

Shader build systems may produce 10k+ or even 100k+ of permutations and thus an enormous number of shader PDBs.  A few best practices can drastically improve PIX performance when locating the necessary PDBs for a GPU Capture.

1. Name your PDBs with their shader hash.

    When compiling your shaders, you can save the PDB into a .pdb file using either a custom specified file name or using the shader's hash.  It is recommended that you always use the shader's hash as this will allow PIX a much easier time when locating PDBs later.  This is very easy to accomplish:

   ```dos
   :: Instead of specifying the shader PDB file name like:
   dxc.exe myshader.hlsl /Zi /Fd C:\path\to\pdbs\myshader.pdb
   :: Just specify a directory to save the PDBs:
   dxc.exe myshader.hlsl /Zi /Fd C:\path\to\pdbs\
   :: And the shader hash will automatically be used for the filename
   ```

2. Consider using .zip archives to organize large quantities of PDB files, especially over 10k.

    For quantities over 10k PDBs, organizing and enumerating the numerous PDB files can be costly.  PIX supports using .zip archives to store large collections of PDBs and speed up searching.  To get the best results, it is recommended that your PDB .zip archives only contain PDB files (do not zip your entire build output including other non .pdb files) and to always follow recommendation number 1 about file naming using the shader hash.

3. For extremely large quantities of PDB files exceeding 100k, consider organizing your PDB files into multiple .zip archives based upon build frequency.

    PIX can save time and efficiently skip enumerating .zip archives which it has previously scanned if the .zip archive is unchanged. For this reason, with extremely large build systems it is recommended that you organize your shader PDB files into multiple .zip archives, each containing PDBs that share similar build frequency. That way if you rebuild a subset of your shaders, many of the unchanged shaders will not need to update their PDB .zip archives.

    As a starting point recommendation, aim for .zip archives each containing about 5k-50k PDBs (this is not a hard rule, just a good starting point). So, a game with 250,000 shader permutations may want to split their PDBs and organize them into a few dozen .zip archives based upon the game's levels, materials, or graphics subsystem. Then simply point PIX at the directory with all of the resulting .zip archives.

    For this quantity of PDBs it is extremely important that you follow recommendation number 1 about file naming using the shader hash for the best performance.


## Slim PDBs

A Slim PDB is generated using /Zs when compiling a shader. The resulting PDB contains only the source files and compilation args and does not have the full debug info, but is significantly smaller in size than a full PDB. With a Slim PDB, PIX can display the shader source and compilation args, but shader debugging and inline HLSL are disabled. To use with these features, you can generate a full PDB by opening the **Commands** panel from the toolbar at the top of the view.

The updated shader will appear as a Compiler Options edit via Edit-and-Continue and will be patched into playback. As with any other edit, PIX will update disassembly, event timings, render output, and anything else changed by the new shader.

Note: If a different version of the compiler is used to generate the full PDB (PIX ships with the latest compiler), different IL and GPU instructions can be produced as a result and PIX will notify you of the difference. To use a specific compiler, you can replace the compiler dlls in C:\\Program Files (x86)\\Microsoft GDK\\bin\\Scarlett\\pixsc for Xbox Series X&#124;S or C:\\Program Files (x86)\\Microsoft GDK\\bin\\XboxOne\\pixsc for Xbox One and then re-open the capture.

## Saving PIX GPU Captures with PDBs

When a PIX GPU capture is opened, PIX will attempt to load any missing shader PDBs from the PDB search path as described above. Once PIX has finished locating the available shader PDBs, the .xpix capture file will embed these PDB files into the capture when next saved. If the PDBs are embedded in the .xpix file, the original PDB files no longer need to be located from the PDB search path on any future opening of this GPU capture. This can greatly simplify working with PIX GPU captures when a colleague or other individual needs to open and analyze them. The best practice is to save your PIX captures when prompted with "Shader PDB files have been resolved" so that the PIX GPU capture now contains everything it needs.

![Screenshot of the PIX save prompt with the message Shader PDB files have been resolved.](pix-gpu-capture-save-resolved-pdbs.png)

## PDB Shader Hash vs PDB GUID

The following information is relevant if you are manually naming your PDB files or directly working with the shader hash itself.

The PDB GUID is the same value as the PDB Shader Hash and is a 16-byte value. However, if you are manually naming your PDB files, care should be taken to make sure that the appropriate endianness is used. The PDB Shader Hash is a byte[] of 16-bytes, whereas the PDB GUID is the same data viewed as a GUID and is commonly formatted as a {uint-ushort-ushort-byte[8]}. Little endian behavior will mean the first 8-bytes will appear in a different order between these representations. Please be aware of this difference and take care to use the appropriate format depending upon which tool you are working with.

## PDB Zip64 Support

PIX supports using .zip archives to organize large quantities of PDBs.  However, the ZipArchive library used by PIX does not support the Zip64 extension.  Shader PDB files are not large enough to require the usage of 64-bit file sizes, so most zip tools will not need to use the Zip64 extension.  But if your build tools are designed to utilize this extension, then please keep this compatibility concern in mind when creating your PDB zip archives.

## PIX Rescan PDBs

PIX will scan PDB files when PIX is launched and when a new PDB path is added to the PIX settings.  This can lead to a situation where if a shader is compiled and a new PDB is created while PIX is running, it will not detect the new file until PIX is closed and relaunched.  To help mitigate this occurrence, the Rescan PDBs button in PIX will force PIX to recheck the current PDB search paths and appropriately handle if any newly created PDB files are discovered.

## PIX Shader Library Slim PDBs

PIX supports Ray Tracing shaders compiled with Shader Library Slim PDBs (dxc -T lib_6_x -Zs -Fd).  When using this combination, the shader will have multiple PDB files associated with it from each of the individual shader libraries as well as the Ray Tracing State Object (created via ID3D12Device8::SetCompileTimeShaderPdbPathX).