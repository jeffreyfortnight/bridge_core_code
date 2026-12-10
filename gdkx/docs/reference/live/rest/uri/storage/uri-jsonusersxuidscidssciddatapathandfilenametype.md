---
title: "/json/users/xuid({xuid})/scids/{scid}/data/{pathAndFileName},json"
description: " /json/users/xuid({xuid})/scids/{scid}/data/{pathAndFileName},json"
ms.date: 10/12/2017
ms.topic: article
keywords: xbox live, xbox, games, uwp, windows 10, xbox one
author: joannaleecy
edited: 00/00/0000
permissioned-type: public
---

# /json/users/xuid({xuid})/scids/{scid}/data/{pathAndFileName},json
Downloads, uploads, or deletes a file. 
The domain for these URIs is `titlestorage.xboxlive.com`.
 
  * [URI parameters](#ID4EV)
 
<a id="ID4EV"></a>

 
## URI parameters
 
| Parameter| Type| Description| 
| --- | --- | --- | 
| xuid| unsigned 64-bit integer| The Xbox User ID (XUID) of the player who making the request.| 
| scid| guid| the ID of the service config to look up.| 
| pathAndFileName| string| Path and file name for the item to be accessed. Valid characters for the path portion (up to and including the final forward slash) include uppercase letters (A-Z), lowercase letters (a-z), numbers (0-9), underscore (_), and forward slash (/). The path portion may be empty. Valid characters for the file name portion (everything after the final forward slash) include uppercase letters (A-Z), lowercase letters (a-z), numbers (0-9), underscore (_), period (.), and hyphen (-). The file name may not be empty, end in a period or contain two consecutive periods.| 
  
<a id="ID4EFC"></a>

 
## Valid methods

[DELETE](./uri-jsonusersxuidscidsscid.md)

&nbsp;&nbsp;Deletes a file. 

[GET](./uri-jsonusersxuidscidsscid.md)

&nbsp;&nbsp;Downloads a file.

[PUT](./uri-jsonusersxuidscidsscid.md)

&nbsp;&nbsp;Uploads a file. Multi-block upload is not supported for data of type json. 
 
<a id="ID4EVC"></a>

 
## See also
 
<a id="ID4EXC"></a>

 
##### Parent 

[Title Storage URIs](../gdk-dev\console-dev\overviews\file-system/storage.md)

   



