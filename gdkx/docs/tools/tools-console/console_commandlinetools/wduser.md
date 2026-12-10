---
author: aablackm
title: "Manage user accounts (wduser.exe)"
description: "Deletes, controls sign-in state, and manages other user accounts for testing and development purposes."
kindex:
- wduser.exe
- Xbox services, test user
- Xbox services, subscription type
- Xbox services, Manage user accounts (wduser.exe)
ms.topic: article
edited: 05/29/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# Manage user accounts (wduser.exe)  

Use this tool to delete, control sign-in state, and manage other user accounts for testing and development purposes.  

| Command | Description |
| --- | --- |
| [signin](#wduser_signin) | Signs the specified user in to the device |
| [signout](#wduser_signout) | Signs the specified user out of the device  |
| [delete](#wduser_delete) | Removes the specified user from the device  |
| [deleteall](#wduser_deleteall) | Removes all users from the device  |
| [autosignin](#wduser_autosignin) | Marks a user to automatically sign in when the device turns on or to not automatically sign in | 
| [addsponsored](#wduser_addsponsored) | Signs a sponsored user in to the device |

<a id="wduser_signin"></a>

## wduser signin  

Signs the specified user in to the device. If the password is required or the user isn't present on the device, a base64-encoded password must be provided. 
The encoding doesn't provide any security but is designed to avoid special character errors when stored in a script.

``` wduser signin <email> [<base64 encoded password>]  ```  

| Option | Description |   
| --- | --- |  
| `email` | The user's email address. |  
|`base64 encoded password` | The user's base64-encoded password. |

<a id="wduser_signout"></a>

## wduser signout  

Signs the specified user out of the device.  

``` wduser signout <email> ```

| Option | Description |   
| --- | --- |  
| `email` | The user's email address. |  

<a id="wduser_delete"></a>

## wduser delete  

Removes the specified user from the device.  

``` wduser delete <email> ```

| Option | Description |   
| --- | --- |  
| `email` | The user's email address. |  

<a id="wduser_deleteall"></a>

## wduser deleteall  

Removes all users from the device.  

``` wduser deleteall ```


<a id="wduser_autosignin"></a>

## wduser autosignin  

Marks a user to automatically sign in when the device turns on or to not automatically sign in.  

``` wduser autosignin <email> <status> ```

| Option | Description |   
| --- | --- |  
| `email` | The user's email address. |  
| `status` | The new state for `autosignin`. The allowed values are on and off. |

<a id="wduser_addsponsored"></a>

## wduser addsponsored  

Signs a sponsored user in to the device. A regular user is required to be signed in for this method to succeed.  

``` wduser addsponsored ```

## See also
 [Console Command-line tools](./consolecommandlinetools.md)  

 [XTF transport errors](../commandlinetools/xtf-transport-errors.md)


