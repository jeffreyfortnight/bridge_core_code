---
author: aablackm
title: "User management (xbuser.exe)"
description: "Adds a user to, removes a user from, signs a user in to, or signs a user out of a dev kit."
ms.assetid: 4658f8df-2ff8-3c03-1c13-287e6fc96600
kindex:
- User Management (xbuser.exe)
- xbuser.exe
ms.topic: article
edited: 10/23/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# User management (xbuser.exe)
   
  
Use this tool to add a user to, remove a user from, sign a user in to, or sign a user out of a Development Kit. This tool provides the following subcommands and functions.  
 
<table> 
<tr> <th>

Command</th> <th>

Description</th> </tr>
 
<tr> <td><a href="#xbuser_add">xbuser add</a></td> <td>Adds a user to the console.</td> </tr>
 
<tr> <td><a href="#xbuser_addsponsored">xbuser addsponsored</a></td> <td>Adds a sponsored user to the console and signs the user in. </td> </tr>
 
<tr> <td><a href="#xbuser_delete">xbuser delete</a></td> <td>Deletes the user with the specified ID or email address.</td> </tr>
 
<tr> <td><a href="#xbuser_deleteall">xbuser deleteall</a></td> <td>Deletes all the users from the console.</td> </tr>
 
<tr> <td><a href="#xbuser_list">xbuser list</a></td> <td>Lists all the users of the console.</td> </tr>
 
<tr> <td><a href="#xbuser_signin">xbuser signin</a></td> <td>Signs the user in with the specified ID or email address. If the user doesn't already exist on the console, the user is added to it.</td> </tr>
 
<tr> <td><a href="#xbuser_signout">xbuser signout</a></td> <td>Signs the user out with the specified ID or email address.</td> </tr>
 </table>

 

<a id="xbuser_add"></a>

## xbuser add  
  
Adds a user to the console. Adds an *existing* account&mdash;doesn't create a new account.  
  
Added users persist through dev kit switches to and from retail. Added users also persist through a dev kit recovery if a factory reset isn't performed.  
   
<table>
<tr><td><b>xbuser add</b> [/e[:]<i>email address</i>]</td></tr>
</table>


<table>
<tr><th>

Option</th><th>

Description</th></tr>

<tr><td>/e[:]<i>email address</i></td><td> The email address of the user to be added to the console </td></tr>
<tr><td>/LC</td><td>Specify the locale code. Used to override the default locale code</td></tr>

</table>

[Return to the top of this article.](./xbuser.md)  


  
<a id="xbuser_addsponsored"></a>

## xbuser addsponsored  
  
Adds a sponsored user to the console and signs the user in.   
  
Guest users are associated with an account that's already signed in. The system picks a currently signed-in user to be the sponsor. Further calls to <b>addsponsored</b> continue to use that user for all subsequent sponsored users. If the selected user gets signed out, all sponsored users are signed out at that time.  
  
The <b>addsponsored</b> command fails if no users are signed in.  
 
<table>
<tr><td><b>xbuser addsponsored </b>

</td></tr>
</table>
  
[Return to the top of this article.](./xbuser.md)  
 

  
<a id="xbuser_delete"></a>

## xbuser delete  

Deletes a user from the console.  
 
<table>
<tr><td><b>xbuser delete</b> [/i:&lt;userId>&#124;/e:&lt;email address>]
</td></tr>
</table>

 
<table>
<tr><th>

Option</th><th>

Description</th></tr>

<tr><td>/i:&lt;userId>&#124;/e:&lt;email address></td><td> The ID or email address of the user to be deleted </td></tr>
<tr><td>/LC</td><td>Specify the locale code. Used to override the default locale code.</td></tr>
</table>
  
[Return to the top of this article.](./xbuser.md)  
 

 
  
<a id="xbuser_deleteall"></a>

## xbuser deleteall  
  
Deletes all the users from the console.  
 
<table>
<tr><td><b>xbuser deleteall </b>

</td></tr>
</table>
  
[Return to the top of this article.](./xbuser.md)  
 

  
<a id="xbuser_list"></a>

## xbuser list  
  
Lists all the users of the console.  
 
<table>
<tr><td><b>xbuser list </b>

</td></tr>
</table>
  
[Return to the top of this article.](./xbuser.md)  
 

  
<a id="xbuser_signin"></a>

## xbuser signin  
   
  
Signs in the user by using the specified ID or email address. If the user doesn't already exist on the console, the user is added to it.  
 
<table>
<tr><td><b>xbuser signin</b> [/i:&lt;userId>&#124;/e:&lt;email address>] [/p:password]</td></tr>
</table>
 
<table>
<tr><th>Option</th><th>Description</th></tr>
<tr><td>/i:&lt;userId>&#124;/e:&lt;email address></td><td> The ID or email address of the user to sign in.</td></tr>

<tr><td>/p:password</td><td> The user's password. The password is used for authentication only and isn't stored on the console. The password is optional if a valid token already exists on the console from a previous sign-in by using this tool or the Sign-In app. 

In this release, the password isn't encrypted when it's passed to the console over the network. If this condition concerns you for your network environment, use the Sign-In app on the console to sign the user in. You can then use this tool to sign the user in without passing in the password.

A password is required for accounts whose sign-in and security preferences is set to "Lock it down."
 </td></tr>
<tr><td>/LC</td><td>Specify the locale code. Used to override the default locale code</td></tr>
</table>

[Return to the top of this article.](./xbuser.md)  



<a id="xbuser_signout"></a>

## xbuser signout  
   
Signs the user out by using the specified ID or email address.  
 
<table>
<tr><td><b>xbuser signout</b> [/i:&lt;userId>&#124;/e:&lt;email address>]

</td></tr>
</table>


<table>
<tr><th>

Option</th><th>

Description</th></tr>

<tr><td>/i:&lt;userId>&#124;/e:&lt;email address></td><td> The ID or email address of the user to sign out </td></tr>
<tr><td>/LC</td><td>Specify the locale code. Used to override the default locale code</td></tr>
</table>

[Return to the top of this article.](./xbuser.md)  

  
<a id="ID4EDAAE"></a>

## Error codes  

The `xbuser` tool provides details on some errors by echoing HRESULT values to `stdout`.  
<table> 
<tr> <th>

Error code</th> <th>

Meaning</th> </tr>
 
<tr> <td>0x80048823</td> <td>The email address isn't a valid email address.</td> </tr>
 
<tr> <td>0x8004882E</td> <td>The console doesn't store the password for the specified user. You must supply a password as part of the sign-in operation. </td> </tr>
 
<tr> <td>0x80048821</td> <td>The password for the specified user isn't valid.</td> </tr>
 
<tr> <td>0x8015DC16</td> <td>The specified user is signed in on another console.</td> </tr>
 </table>


