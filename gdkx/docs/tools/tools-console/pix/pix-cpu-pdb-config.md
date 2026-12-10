---
author: aablackm
title: "Configuring PIX to access PDBs for CPU captures"
description: "Describes the settings needed to configure PIX to find Program Databases (PDBs)."
ms.assetid: 51c96aba-250e-295f-4488-eb5c72b44539
kindex:
- Configuring PIX to access PDBs for CPU Captures
- PIX, Configuring PIX to access PDBs for CPU Captures
- Configuring PIX to access PDBs for CPU Captures (PIX)
- PDB
- fastlink
ms.author: stevenpr
ms.topic: article
edited: '08/27/2019'
ms.date: '08/01/2022'
permissioned-type: private
---

# Configuring PIX to access PDBs for CPU captures

CPU captures in PIX require access to your title's Program Databases (PDBs) to properly display functions names in callstacks, sampled function analysis and so on.

## Generating full PDBs

PIX requires a title's PDBs to be generated using the */DEBUG:FULL* linker switch.  PDBs generated with the */DEBUG:FASTLINK* linker switch are not sufficient.  Note that, depending on the version of Visual Studio you are using, the linker switch */DEBUG* specified without the *FULL* or *FASTLINK* option, may default to *FASTLINK*.

If you see functions named "unknown" in the PIX UI, make sure that you are not using *FASTLINK* PDBs.  The following figure shows the */DEBUG:FULL* linker option in the Visual Studio UI.

![Specifying a FULL PDB in Visual Studio](pix_cpu_pdb_full.png)

## Setting symbol paths

If you're profiling on the same development PC you just built your title on, the path to the PDB that the compiler stored in your title's modules is typically all PIX needs to locate the PDB. However, there are scenarios in which you need to explicitly tell PIX where your PDBs are located. This situation often occurs if you're profiling your title on a different development PC than the one you built your title on. In this case, you can point PIX to your PDBs either by setting the _NT_SYMBOL_PATH environment variable or by using the **PDB Search Paths** option on PIX's **Settings** page. If you're using the _NT_SYMBOL_PATH environment variable to configure PIX to find your PDBs, remember to select the **Use _NT_SYMBOL_PATH** checkbox on the **Settings** page.

![PIX Settings page](pix_cpu_pdb_settings.png)    

You may also find it useful to configure PIX so that it can access the PDBs for the Game OS components supplied by Microsoft as part of the Microsoft Game Development Kit (GDK). Configuring PIX in this way will give you more complete callstacks in [Timing Captures](./new-timing-captures.md), for example.  

Some of the Game OS symbols are installed on your development PC by Microsoft Game Development Kit (GDK) setup, while others are available on the Microsoft public symbol servers.

The Game OS symbols installed by setup are located on the development PC in *C:\Program Files (x86)\Microsoft GDK\<edition number>\GXDK\gameKit\symbols*.

To configure PIX to access the Game OS symbols, add both the path to the symbols on the local PC, as well as the URL to the Microsoft symbol server as shown in the following screenshot.

![PIX Game OS symbols configuration](pix_cpu_game_os_pdbs.png)

## Reloading symbols

If you make changes to your symbol path settings while a [Timing Capture](./new-timing-captures.md) is open, use the **Reload Symbols** menu option on the **Manage Symbols** menu in the upper right corner of the capture to cause PIX to re-process the symbols.

![The Manage Symbols menu](pix_new_timing_capture_manage_symbols_menu.png)

## See also  

 [PIX](../tools\tools-console\pix\gpu/pix-gpu-resources.md)



