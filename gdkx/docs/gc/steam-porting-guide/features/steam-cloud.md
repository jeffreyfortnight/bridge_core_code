---
author: sdgmiller
title: "Cloud storage"
description: "Describes how to implement the equivalents in the GDK to the cloud features in Steam."
kindex: cloud storage
ms.author: jahiggin
ms.topic: conceptual
edited: 05/08/2020
ms.date: '08/01/2022'
permissioned-type: secret
---

# Cloud storage

Steam enables cloud storage in one of two ways. You can make all your reads/writes by using the
`ISteamRemoteStorage` API methods, which write files to the game's storage folder on the local hard drive and sync them to the
cloud. Optionally, you can make all your reads/writes directly to the computer's file system, and then use Steam Auto-Cloud to automatically sync the local folder
containing the game data to the cloud.

While the Microsoft Game Development Kit (GDK) doesn't have an equivalent functionality to Steam Auto-Cloud, it does have a [simplified
wrapper](https://learn.microsoft.com/gaming/gdk/_content/gc/system/overviews/game-save/game-saves-simplified-wrapper) of the more complex `XGameSaves` API that offers similar functionality to the methods of `ISteamRemoteStorage`.
Because of its similarity to writing files locally or with the Steam remote storage
API, this topic focuses on using the simplified wrapper.

> **Note:**    
> The full, nonwrapped `XGameSaves` API offers more functionality and flexibility than this simple wrapper. If you'd like to use any of the functionality of that API, you shouldn't use the wrapper because games should never flip from one to the other or mix and match API calls between the two. For more information about the `XGameSaves` API, see [Game saves](https://learn.microsoft.com/gaming/gdk/_content/gc/system/overviews/game-save/game-saves).

The following code examples show how basic file operations work in the Steamworks SDK and the Microsoft Game Development Kit (GDK),
accompanied by some subtle differences between the two APIs.

## File operation comparisons  

The following code examples show how to accomplish basic file operations in the Steamworks Remote Storage API and the GDK
equivalent. They assume that the `provider` variable holds a pointer to an initialized
`Microsoft::Xbox::Wrappers::GameSave::Provider` object.

If you aren't using the Steam Remote Storage API but instead opted to use Steam Auto-Cloud, replace the Remote Storage
API calls with their file system API equivalents.

### Reading a file

#### Steamworks

```cpp
int32 size = SteamRemoteStorage()->GetFileSize("MyFile.json");
if (size > 0) 
{
    char *buffer = new char[size];
    bool result = SteamRemoteStorage()->FileRead("MyFile.json", buffer, size);
}           
```
or
```cpp
int32 size = GetFileSize("MyFile.json");
if (size > 0)
{
    m_readResult = SteamRemoteStorage()->FileReadAsync("MyFile.json", 0, size);
    // Check the value of m_readResult in callback for error handling.
    STEAM_CALLBACK(MyGameClass, OnFileReadCompleted, RemoteStorageFileReadAsyncComplete_t);
}
```

#### GDK

```cpp
BlobData data = provider->Load("SaveSlot1", "MyData");
if(!data.empty())
{
    // Iterate over the data to read bytes from the file.
}
else
{
    // Couldn't find the container/blob name.
}
```

#### Reference documentation 
[Microsoft.Xbox.Wrappers.XGameSave.Provider.Load](https://learn.microsoft.com/gaming/gdk/_content/gc/reference/system/Wrappers/classes/provider/methods/xgamesave_wrapper_provider_load)

### Writing a file

#### Steamworks

```cpp
std::string saveData = "{progress: 25}";
SteamRemoteStorage()->FileWrite("MyFile.json", saveData.c_str(), saveData.size());
```
or
```cpp
std::string saveData = "{progress: 25}";
m_writeResult = SteamRemoteStorage()->FileWriteAsync("MyFile.json", saveData.c_str(), saveData.size());
STEAM_CALLBACK(MyGameClass, OnFileWriteCompleted, RemoteStorageFileWriteAsyncComplete_t);
```

#### Microsoft Game Development Kit (GDK)

```cpp
std::vector<uint8_t> saveData; // Contains the player's data.
HRESULT hr = provider->Save("SaveSlot1", "MyData", saveData.size(), saveData.data());
if(FAILED(hr))
{
  if(hr == E_GS_QUOTA_EXCEEDED)
  {
     // Message that the user must clear out saves for this game.
  }
  else if(hr == E_GS_OUT_OF_LOCAL_STORAGE)
  {
     // Message to the user that they have run out of save space on the local device.
  }
  else if(hr == E_GS_UPDATE_TOO_BIG)
  {
     // Your save size was over 16 MB (GS_MAX_BLOB_SIZE).
  }
  else if(hr == E_GS_HANDLE_EXPIRED)
  {
     // Need to re-create the provider and try again.
     // This can happen if your game was suspended and, during that time, another
     // device initialized a provider for the same user.
  }
  else
  {
     // Log error.
  }
}
```

#### Reference documentation  

[Microsoft.Xbox.Wrappers.XGameSave.Provider.Save](https://learn.microsoft.com/gaming/gdk/_content/gc/reference/system/Wrappers/classes/provider/methods/xgamesave_wrapper_provider_save)

### Delete a file  

On Steam, you can either delete a file in the cloud but retain the local copy (`FileForget`), or delete a file from both
locations (F`ileDelete`). The `XGameSave` wrapper API doesn't have a functionality equivalent to `FileForget`. Its `Delete`
function works like  `FileDelete` in Steamworks. 

#### Steamworks

```cpp
// Delete a file from the cloud but keep it locally.
bool result = SteamRemoteStorage()->FileForget("MyFile.json");
```
or
```cpp
// Delete a file locally AND from the cloud.
bool result = SteamRemoteStorage()->FileDelete("MyFile.json");
```

#### Microsoft Game Development Kit (GDK)

```cpp
// Delete a specific file.
HRESULT hr = provider->Delete("MyContainer", "MyData");
```
or
```cpp
// Delete a set of files in a container. 
std::vector<std::string> toDelete = { "blob1", "blob2", "blob3" };
HRESULT hr = provider->Delete("MyContainer", toDelete);
```
or
```cpp
// Delete all the files in a container.
HRESULT hr = provider->Delete("MyContainer");
```

#### Reference documentation
* [Microsoft.Xbox.Wrappers.XGameSave.Provider.Delete(std::string)](https://learn.microsoft.com/gaming/gdk/_content/gc/reference/system/Wrappers/classes/provider/methods/xgamesave_wrapper_provider_delete_string)
* [Microsoft.Xbox.Wrappers.XGameSave.Provider.Delete(std::string, std::string)](https://learn.microsoft.com/gaming/gdk/_content/gc/reference/system/Wrappers/classes/provider/methods/xgamesave_wrapper_provider_delete_string_string)
* [Microsoft.Xbox.Wrappers.XGameSave.Provider.Delete(std::string, BlobNames)](https://learn.microsoft.com/gaming/gdk/_content/gc/reference/system/Wrappers/classes/provider/methods/xgamesave_wrapper_provider_delete_string_blobnames)

### Get all files

#### Steamworks

```cpp
int32 fileCount = SteamRemoteStorage()->GetFileCount();
for ( int i = 0; i < fileCount; ++i ) {
    int32 fileSize;
    const char *fileName = SteamRemoteStorage()->GetFileNameAndSize( i, &fileSize );
    // Do something with fileSize and fileName.
}
```

#### Microsoft Game Development Kit (GDK)

```cpp
// To get all the files across all containers for the game, make this = ""
// Otherwise, make it a prefix of whichever container's files you'd like.
std::string containerQuery = "";
std::vector<std::string> containers = provider->QueryContainers(containerQuery);

for (auto&& container : containers)
{
    BlobInfoSet blobs = provider->QueryContainerBlobs(container);
    for (auto&& blob : blobs)
    {
        uint32_t blobSize = blob.size;
        std::string blobName = blob.name;
        // Do something with blobSize and blobName.
    }
}
```

#### Reference documentation  

* [Microsoft.Xbox.Wrappers.XGameSave.Provider.QueryContainers](https://learn.microsoft.com/gaming/gdk/_content/gc/reference/system/Wrappers/classes/provider/methods/xgamesave_wrapper_provider_querycontainers)
* [Microsoft.Xbox.Wrappers.XGameSave.Provider.QueryContainerBlobs](https://learn.microsoft.com/gaming/gdk/_content/gc/reference/system/Wrappers/classes/provider/methods/xgamesave_wrapper_provider_querycontainerblobs)

### Check available space

In the following examples, `totalBytes` is the amount of space your game is given on the cloud storage provider, and
`availableBytes` is the amount of free space remaining (that is, `availableBytes` = `totalBytes` &ndash; `bytesUsed`).

#### Steamworks  

```cpp
uint64 totalBytes, availableBytes;
SteamRemoteStorage()->GetQuota(&totalBytes, &availableBytes);
```

#### Microsoft Game Development Kit (GDK)

```cpp
// totalBytes is always 256 MB.
int64_t availableBytes = provider->GetQuota();
```

#### Reference Documentation  

 [Microsoft.Xbox.Wrappers.XGameSave.Provider.GetQuota](https://learn.microsoft.com/gaming/gdk/_content/gc/reference/system/Wrappers/classes/provider/methods/xgamesave_wrapper_provider_getquota)

## Terminology differences  

On Steam, remote storage data is managed as files, which work like files on a local hard drive. Reads and writes are done by
specifying which files you would like to read/write to, and getting/setting the bytes that are contained in that file.

On the Microsoft Game Development Kit (GDK), the equivalent of the Steam files are *blobs*, and blobs are grouped together in a structure called a *container*.
A container is simply a named group of blobs. Containers can be used to, for example, allow multiple save slots per user with
all the same file names in each slot. If you don't need the extra organizational layer that containers provide, simply
place all your blobs (files) in the same container.

> **Note:**    
> Container names can't have spaces in them. Attempting to access or create a
container name containing a space causes the provider method to return an HRESULT of `0x80830001`: the specified volume doesn't support storage tiers.


## Storage limits  

The Microsoft Game Development Kit (GDK) has a lower maximum blob/file write size and overall storage limit than Steam. On Steam, each file write operation
is limited to 100 mebibytes (MiB). Each file can't be larger than 200 MiB, while the `XGameSave` API and its wrapper don't allow
each blob to be larger than 16 MB and have a maximum storage allowance of 256 MB per user per game. 

If you need to store more than 16 MB of data in a blob, you need to split the data into multiple blobs and
implement a sequential read/write function to read/write the data, one blob at a time.

## Wrapper functions are blocking  

The `ISteamRemoteStorage` interface offers two versions of read/write functions: `FileRead`/`FileWrite` and
`FileReadAsync`/`FileWriteAsync`. The latter are asynchronous functions that call back when the file has been
read/written. The simplified `XGameSave` wrapper functions don't offer asynchronous versions of its equivalents to
`FileRead`/`FileWrite`. However. `Provider::Load` and `Provider::Save` both are blocking, so make sure to keep that in
mind when using them in your game.

For this reason, `Provider::Initialize` *will throw an exception if it's called in the UI thread*.

## Initialization  

You need to include the header file for the wrapper in your game's solution before doing anything else. You can
find it at *%GRDKLatest%\GameKit\Include\xgamesavewrappers.hpp*.

Before using the `XGameSaves` wrapper's methods, you must create an instance of the `Provider` class (which you should
hold a pointer to for the lifetime of your game) and call the `Provider::Initialize` method. Once again, it's important
to note that this method should be called in a separate thread from the UI and will throw an exception if it's called
from the UI thread. Note that, to initialize the wrapper provider, you need to have an `XUserHandle` for the
current user and your game's service configuration identifier (SCID).

```cpp
using namespace Microsoft::Xbox::Wrappers::GameSave;

Provider provider = new Provider();
if(SUCCEEDED(provider->Initialize(userHandle, mySCID)) {
    // Start using the XGameSave wrapper...
```

#### Reference documentation  

[Microsoft.Xbox.Wrappers.XGameSave.Provider.Initialize](https://learn.microsoft.com/gaming/gdk/_content/gc/reference/system/Wrappers/classes/provider/methods/xgamesave_wrapper_provider_initialize)