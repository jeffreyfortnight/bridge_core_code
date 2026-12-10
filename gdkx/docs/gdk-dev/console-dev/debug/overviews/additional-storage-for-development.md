---
author: M-Stahl
title: "Accessing additional storage for development scenarios"
description: "An external USB drive can be used as an alternative place to store files that are required during development. By moving the storage of these files from the hard drive to a USB drive, the file IO performance of your title that's under development will more closely match the retail scenario."
ms.assetid: 83c6192a-e8d4-29bd-bbf1-8b8aec1e8193
kindex:
- Accessing additional storage for development scenarios
- storage, accessing additional storage for development scenarios
- USB drive, accessing additional storage for development scenarios
- external storage, accessing additional storage for development scenarios
ms.topic: article
edited: 12/16/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# Accessing additional storage for development scenarios


Title development scenarios often require the reading and writing of files that aren't required in the retail scenario. Examples of these types of files include profiling and tracing log files, and test-run results. When these development-time files are read from or written to the hard drive, the file IO characteristics of the title are changed significantly from what they are when the title is running in retail mode. The file IO performance of the retail title can't be accurately measured if files needed only during development are stored on the hard drive.  


An external USB drive can be used as an alternative place to store files that are required during development. By moving the storage of these files from the hard drive to a USB drive, the file IO performance of your title under development will more closely match the retail scenario.  


Before using an external USB storage device, you must format it as NTFS by using a PC.  


After formatting the drive for NTFS, you need to place an empty file named $NoSurface in the root of the USB drive.  


After the external drive has been inserted, the additional storage is visible to the title under the path `s:\profiling`. This directory is only present when the title is running.  


The following code sample demonstrates how to create a log file on the external USB storage device.  

```cpp
HANDLE hFile = CreateFile(L"s:\\profiling\\log.txt",
                      GENERIC_WRITE,        // Open for write.
                      0,                    // Don't share.
                      NULL,                 // Default security.
                      CREATE_ALWAYS,        // Overwrite existing.
                      FILE_ATTRIBUTE_NORMAL,// Normal file.
                      NULL);                // No template.
if (hFile != INVALID_HANDLE_VALUE)
{
    // Access log.txt.
    CloseHandle(hFile);
}
else
{
    // The file couldn't be created. The USB drive is likely not present.
}  
```


The presence, or absence, of d:\profiling determines whether a USB drive is available. Note that in the previous sample, the code is written to handle the case in which no USB drive is present. In this case, it's likely that the title would elect to store its development-time files on the console.  


The Xbox One console has several USB ports, so it's possible that more than one external drive might be present. When looking for an external development drive, the system enumerates the USB ports in order and selects the first drive it finds. When a drive is selected, the system creates an XVD on the drive and mounts it at d:\profiling. If more than one drive is present, it's possible that the system may overwrite data on a drive you don't intend when it creates the XVD used to store development files. As a result, we highly recommend that only one drive be plugged in.  


It's also important that the USB drive not be unplugged from the console while the title is trying to write to it or read from it. Any such file IO operations aren't guaranteed to complete, and the title can stop responding while waiting for them to finish.  

> [!NOTE]
> The USB drive must be inserted while the title isn't running for it to show up when the title starts running. The USB drive is mounted on title start and won't be recognized until the title is restarted if the USB drive is inserted while the title is running.  


Files can be copied off the USB drive by using the xbcp command-line tool or the Xbox One Neighborhood. The following example uses xbcp to copy a log file from the USB drive back to the PC. The title must be running for the copy to succeed.  

```
xbcp /x/title xd:\profiling\log.txt  
```

> [!NOTE]
> It's currently not possible to unplug the USB drive from the console, insert it into a PC, and then read the files directly. This capability is expected to be added in a future release.  

<a id="ID4ETB"></a>



## See also  
 [Xbox console game development (environment and tools)](../_content/TOC.md)

