---
author: dmcmahon
title: "Credentials (wdCred.exe)"
description: "Manage network credentials on a console."
kindex: wdCred.exe
ms.author: dmcmahon
ms.topic: article
edited: 00/00/0000
ms.date: 02/06/2023
permissioned-type: private
---

# Credentials (wdCred.exe)  

Use this tool to add, remove, and enumerate the network credentials on a console.  


| Command | Description |
| --- | --- |
| [add](#wdcred_add) | Adds or replaces a network credential on the console |
| [remove](#wdcred_remove) | Removes a network credential from the console |
| [list](#wdcred_list) | Lists all network credentials stored on the console |


<a id="wdcred_add"></a>

## wdcred add  

Adds or replaces a network credential on the console.

``` wdCred add <ServerName> <UserName> <Password> [/verify] ```  

| Option | Description |   
| --- | --- |  
| `Server Name` | The server name with which the credentials are associated. |  
| `Username` | The username to access the network share. |
| `Password` | The password to access the network share. |  
| `Verify` | Verify the credentials before adding them. |  


<a id="wdcred_remove"></a>

## wdcred remove  

Removed a network credential from the console.

``` wdCred remove <ServerName> ```  


<a id="wdcred_list"></a>

## wdcred list

Lists all network credentials stored on the console.

``` wdCred list ```  





## See also  
 [Console Command-line tools](./consolecommandlinetools.md)   

 [XTF transport errors](../commandlinetools/xtf-transport-errors.md)  

