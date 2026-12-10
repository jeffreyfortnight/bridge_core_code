// XStudio 2 public API, C++ style

#pragma once

#include <directxmath.h>

namespace Windows {
namespace Xbox {
namespace Input {
namespace Nui {

//
// Forward declarations
//

struct NUI_FRAME;

} // namespace Nui
} // namespace Input
} // namespace Xbox
} // namespace Windows

namespace Microsoft {
namespace Xbox {
namespace Tools {
namespace XStudio {

//
// Error Codes
//

// XStudio couldn't find a handler for the API that was called.
const HRESULT E_XSTUDIO_INVALID_FUNCTION = __HRESULT_FROM_WIN32(ERROR_INVALID_FUNCTION);

// Tried to do something that isn't allowed, such as calling XStudioMap() on a mapping that's started.
const HRESULT E_XSTUDIO_INVALID_OPERATION = __HRESULT_FROM_WIN32(ERROR_INVALID_OPERATION);

// There was some invalid data somewhere, possibly a corrupt file or mal-formed event.
const HRESULT E_XSTUDIO_INVALID_DATA = __HRESULT_FROM_WIN32(ERROR_INVALID_DATA);

// There are no more items, such as attempting to read an event index that's beyond the end of a stream
const HRESULT E_XSTUDIO_NO_MORE_ITEMS = __HRESULT_FROM_WIN32(ERROR_NO_MORE_ITEMS);

// More data is available.  This generally means the passed-in buffer was too small.
const HRESULT E_XSTUDIO_MORE_DATA = __HRESULT_FROM_WIN32(ERROR_MORE_DATA);

// XStudio is not connected
const HRESULT E_XSTUDIO_NOT_CONNECTED = __HRESULT_FROM_WIN32(ERROR_NOT_CONNECTED);

// XStudio cannot connect
const HRESULT E_XSTUDIO_CANNOT_CONNECT = __HRESULT_FROM_WIN32(WSAECONNRESET);

// Something is already in use, such a stream already being mapped.
const HRESULT E_XSTUDIO_BUSY = __HRESULT_FROM_WIN32(ERROR_BUSY);

// Something already exists.
const HRESULT E_XSTUDIO_ALREADY_EXISTS = __HRESULT_FROM_WIN32(ERROR_ALREADY_EXISTS);

// Something wasn't found
const HRESULT E_XSTUDIO_NOT_FOUND = __HRESULT_FROM_WIN32(ERROR_NOT_FOUND);

// XStudio is already connection
const HRESULT E_XSTUDIO_CONNECTION_ACTIVE = __HRESULT_FROM_WIN32(ERROR_CONNECTION_ACTIVE);

// The XStudio devkit service already has a connection
const HRESULT E_XSTUDIO_CONNECTION_REFUSED = __HRESULT_FROM_WIN32(ERROR_CONNECTION_REFUSED);

// Something isn't ready, try again later.
const HRESULT E_XSTUDIO_NOT_READY = __HRESULT_FROM_WIN32(ERROR_NOT_READY);

// The disk is full
const HRESULT E_XSTUDIO_DISK_FULL = __HRESULT_FROM_WIN32(ERROR_DISK_FULL);

// Something timed out
const HRESULT E_XSTUDIO_TIMEOUT = __HRESULT_FROM_WIN32(ERROR_TIMEOUT);

// The specified tick is invalid.  Probably because it's from before the recording started.
const HRESULT E_XSTUDIO_INVALID_TICK = __HRESULT_FROM_WIN32(ERROR_INVALID_TIME);

// A required module was not found
const HRESULT E_XSTUDIO_MODULE_NOT_FOUND = __HRESULT_FROM_WIN32(ERROR_MOD_NOT_FOUND);

// The specified path was not found
const HRESULT E_XSTUDIO_PATH_NOT_FOUND = __HRESULT_FROM_WIN32(ERROR_PATH_NOT_FOUND);

// The specified file was not found
const HRESULT E_XSTUDIO_FILE_NOT_FOUND = __HRESULT_FROM_WIN32(ERROR_FILE_NOT_FOUND);


//
// Constants
//

// XStudio uses a 100-nanosecond tick interval on all platforms.
// This matches the WIN32 FILETIME structure, as well as the managed TimeSpan.
const UINT64 XSTUDIO_TICKS_PER_SECOND = 10 * 1000 * 1000;

// A constant for representing an invalid tick.
const UINT64 XSTUDIO_TICK_INVALID = (UINT64)-1;

// Indicates an unspecified guid.
const GUID XSTUDIO_NULL_GUID = {0, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0} };

// Maximum length in chars of a metadata key string, including the null terminator
const UINT32 XSTUDIO_MAX_METADATA_KEY_LENGTH = 64;

// Maximum size, in bytes, of a metadata key string, including the null terminator.
const UINT32 XSTUDIO_MAX_METADATA_KEY_SIZE = XSTUDIO_MAX_METADATA_KEY_LENGTH * sizeof(wchar_t);

// Maximum length of a stream type name.  Passing in a longer name will result in truncation.
const UINT32 XSTUDIO_MAX_STREAM_TYPE_NAME = 64;

// Maximum length of a client name.  Passing in a longer name will result in truncation.
const UINT32 XSTUDIO_MAX_CLIENT_NAME = 64;

// Maximum number of registered clients
const UINT32 XSTUDIO_MAX_CLIENTS = 64;

// Maximum number of streams per client
const UINT32 XSTUDIO_MAX_CLIENT_STREAMS = 64;

// Maximum size of the index blob
const UINT32 XSTUDIO_MAX_INDEXBLOB_SIZE = 256;

//
// Types
//

struct XStudioBufferAndSizeConst
{
    const void* pBuffer;
    UINT32 Size;
};


// Specifies the location of an XStudioObject
enum XSTUDIO_LOCATION
{
    XSTUDIO_LOCATION_INVALID = 0,
    XSTUDIO_LOCATION_PC = 2,
    XSTUDIO_LOCATION_DEVKIT = 3,
};


enum XSTUDIO_CONTROL_STATE
{
    XSTUDIO_CONTROL_STATE_INVALID = 0,
    XSTUDIO_CONTROL_STATE_STOPPED,
    XSTUDIO_CONTROL_STATE_STARTED,
    XSTUDIO_CONTROL_STATE_PAUSED,
};


// The property contains Personally-Identifiable Information
static const UINT16 XSTUDIO_METADATA_FLAG_PII = 0x0008;

// The file will bypass the windows file cache for more consistency.
static const UINT32 XSTUDIO_FILE_FLAG_SEQUENTIAL = 0x0001;
static const UINT32 XSTUDIO_FILE_FLAG_UNCACHED = XSTUDIO_FILE_FLAG_SEQUENTIAL;

// Specify the size of the buffer used when XSTUDIO_FILE_FLAG_UNCACHED is used
static const UINT32 XSTUDIO_FILE_FLAG_UNCACHED_4MB     = 0x10;
static const UINT32 XSTUDIO_FILE_FLAG_UNCACHED_8MB     = 0x20;
static const UINT32 XSTUDIO_FILE_FLAG_UNCACHED_16MB    = 0x30;
static const UINT32 XSTUDIO_FILE_FLAG_UNCACHED_32MB    = 0x40;
static const UINT32 XSTUDIO_FILE_FLAG_UNCACHED_64MB    = 0x50;
static const UINT32 XSTUDIO_FILE_FLAG_UNCACHED_128MB   = 0x60;
static const UINT32 XSTUDIO_FILE_FLAG_UNCACHED_256MB   = 0x70;
static const UINT32 XSTUDIO_FILE_FLAG_UNCACHED_512MB   = 0x80;
static const UINT32 XSTUDIO_FILE_FLAG_UNCACHED_1GB     = 0x90;
static const UINT32 XSTUDIO_FILE_FLAG_UNCACHED_2GB     = 0xA0;
static const UINT32 XSTUDIO_FILE_FLAG_UNCACHED_4GB     = 0xB0;
static const UINT32 XSTUDIO_FILE_FLAG_UNCACHED_8GB     = 0xC0;
static const UINT32 XSTUDIO_FILE_FLAG_UNCACHED_16GB    = 0xD0;
static const UINT32 XSTUDIO_FILE_FLAG_UNCACHED_32GB    = 0xE0;
static const UINT32 XSTUDIO_FILE_FLAG_UNCACHED_64GB    = 0xF0;
static const UINT32 XSTUDIO_FILE_FLAG_UNCACHED_BUFFER_SIZE_MASK = 0xF0;

// The stream can be mapped as a source
static const UINT32 XSTUDIO_STREAM_FLAG_CAN_PRODUCE = 0x0100;

// The stream can be mapped as a sink
static const UINT32 XSTUDIO_STREAM_FLAG_CAN_CONSUME = 0x0200;


__interface IXStudioStream;
__interface IXStudioStreamParent;
__interface IXStudioFile;

#define XSINTERFACE(guidString) __interface __declspec(uuid(guidString))

XSINTERFACE("{E7B5BB15-1759-44EA-B33D-C096E57E3304}")
IXStudioEvent : public IUnknown
{
    virtual const GUID& GetStreamType() = 0;
    virtual UINT32 GetEventIndex() = 0;
    virtual UINT64 GetTick() = 0;
    virtual UINT32 GetDataSize() = 0;
    virtual const XStudioBufferAndSizeConst& GetIndexBlob() = 0;
    virtual UINT32 GetDataCount() = 0;
    virtual const XStudioBufferAndSizeConst& GetData(_In_ UINT32 index) = 0;
    virtual const GUID& GetSemanticId() = 0;
};


XSINTERFACE("{58EBED8E-FDFC-4FEE-83D2-EA0F287E6428}")
IXStudioRecording : public IUnknown
{
    virtual XSTUDIO_CONTROL_STATE GetState() = 0;

    // NOTE: Stop()ing and re-Start()ing a recording is NOT allowed.
    virtual HRESULT Start() = 0;
    virtual HRESULT Stop() = 0;

    virtual UINT64 GetCurrentTick() = 0;

    virtual HRESULT SetMetaData(
        _In_z_ const wchar_t* key,
        _In_z_ const wchar_t* value
    ) = 0;

    virtual HRESULT SetMetaData(
        _In_ UINT16 flags,
        _In_z_ const wchar_t* key,
        _In_z_ const wchar_t* value
    ) = 0;

    virtual HRESULT SetBinaryMetaData(
        _In_ UINT16 flags,
        _In_ const GUID& key,
        _In_bytecount_(valueSize) const void* pValue,
        _In_ UINT32 valueSize
    ) = 0;

    // NOTE: Will fail before the recording has been Start()ed successfully
    virtual HRESULT SetStreamMetaData(
        _In_ const GUID& streamType,
        _In_ UINT16 flags,
        _In_z_ const wchar_t* key,
        _In_z_ const wchar_t* value
    ) = 0;

    // NOTE: Will fail before the recording has been Start()ed successfully
    virtual HRESULT SetStreamBinaryMetaData(
        _In_ const GUID& streamType,
        _In_ UINT16 flags,
        _In_ const GUID& key,
        _In_bytecount_(valueSize) const void* pValue,
        _In_ UINT32 valueSize
    ) = 0;
};

XSINTERFACE("{B13BD22B-1189-4966-93E5-7FE4A7C2179E}")
IXStudioPlayback : public IUnknown
{
    virtual XSTUDIO_CONTROL_STATE GetState() = 0;

    virtual bool GetTimingEnabled() = 0;
    virtual HRESULT SetTimingEnabled(_In_ bool value) = 0;

    virtual HRESULT Start(_In_ bool startPaused = false) = 0;
    virtual HRESULT Stop() = 0;
    virtual UINT64 GetCurrentTick() = 0;
    virtual HRESULT GetTickRange(
        _Out_opt_ UINT64* pStartTick,
        _Out_opt_ UINT64* pEndTick
    ) = 0;
    virtual HRESULT Pause() = 0;
    virtual HRESULT Resume() = 0;
    virtual HRESULT Seek(_In_ UINT64 tick) = 0;

    // Pass XSTUDIO_TICK_INVALID to clear the pause point.
    virtual HRESULT SetPausePoint(_In_ UINT64 tick) = 0;

    // Returns XSTUDIO_TICK_INVALID if not set.
    virtual UINT64 GetPausePoint() = 0;

    // Pass XSTUDIO_NULL_GUID to single-step any stream.
    virtual HRESULT SingleStep(_In_ const GUID& streamType) = 0;

    virtual HRESULT GetMetaData(
        _In_z_ const wchar_t* key,
        _Out_opt_z_bytecapcount_(*pValueSize) wchar_t* value,
        _Inout_ UINT32* pValueSize
    ) = 0;

    virtual HRESULT GetMetaData(
        _Inout_opt_ UINT16* pFlags,
        _In_z_ const wchar_t* key,
        _Out_opt_z_bytecapcount_(*pValueSize) wchar_t* value,
        _Inout_ UINT32* pValueSize
    ) = 0;

    virtual HRESULT GetMetaDataKeys(
        _In_ UINT16 flags,
        _Out_opt_bytecapcount_(*pBufferSize) _Post_ _NullNull_terminated_ wchar_t* pBuffer,
        _Inout_ UINT32* pBufferSize
    ) = 0;

    virtual HRESULT GetBinaryMetaData(
        _Inout_opt_ UINT16* pFlags,
        _In_ const GUID& key,
        _Out_opt_bytecapcount_(*pValueSize) void* pValue,
        _Inout_ UINT32* pValueSize
    ) = 0;

    virtual HRESULT GetBinaryMetaDataKeys(
        _In_ UINT16 flags,
        _Out_opt_capcount_(*pKeyCount) GUID* pKeys,
        _Inout_ UINT32* pKeyCount
    ) = 0;

    virtual HRESULT GetStreamMetaData(
        _In_ const GUID& streamType,
        _Inout_opt_ UINT16* pFlags,
        _In_z_ const wchar_t* key,
        _Out_opt_z_bytecapcount_(*pValueSize) wchar_t* value,
        _Inout_ UINT32* pValueSize
    ) = 0;

    virtual HRESULT GetStreamMetaDataKeys(
        _In_ const GUID& streamType,
        _In_ UINT16 flags,
        _Out_opt_bytecapcount_(*pBufferSize) _Post_ _NullNull_terminated_ wchar_t* pBuffer,
        _Inout_ UINT32* pBufferSize
    ) = 0;

    virtual HRESULT GetStreamBinaryMetaData(
        _In_ const GUID& streamType,
        _Inout_opt_ UINT16* pFlags,
        _In_ const GUID& key,
        _Out_opt_bytecapcount_(*pValueSize) void* pValue,
        _Inout_ UINT32* pValueSize
    ) = 0;

    virtual HRESULT GetStreamBinaryMetaDataKeys(
        _In_ const GUID& streamType,
        _In_ UINT16 flags,
        _Out_opt_capcount_(*pKeyCount) GUID* pKeys,
        _Inout_ UINT32* pKeyCount
    ) = 0;

    virtual HRESULT SetInOutPoints(
        UINT64 inPoint,
        UINT64 outPoint
    ) = 0;

    virtual HRESULT GetInOutPoints(
        _Out_opt_ UINT64* pInPoint,
        _Out_opt_ UINT64* pOutPoint
    ) = 0;

    virtual HRESULT SetLoopCount(
        UINT32 loopCount // number of times to loop. loopCount = 1 means play twice.
    ) = 0;

    virtual UINT32 GetLoopCount() = 0;

    virtual UINT32 GetCurrentLoopCount() = 0;
};


XSINTERFACE("{1EDBD057-DE87-42FE-82E6-3CC478A301DB}")
IXStudioFileIterator : public IUnknown
{
    virtual HRESULT GetTickRange(
        _Out_opt_ UINT64* pStartTick,
        _Out_opt_ UINT64* pEndTick
    ) = 0;

    virtual HRESULT Seek(_In_ UINT64 tick) = 0;
    virtual HRESULT GetNextEvent(_Outptr_ IXStudioEvent** ppEvent) = 0;

    virtual HRESULT GetMetaData(
        _In_z_ const wchar_t* key,
        _Out_opt_z_bytecapcount_(*pValueSize) wchar_t* value,
        _Inout_ UINT32* pValueSize
    ) = 0;

    virtual HRESULT GetMetaData(
        _Inout_opt_ UINT16* pFlags,
        _In_z_ const wchar_t* key,
        _Out_opt_z_bytecapcount_(*pValueSize) wchar_t* value,
        _Inout_ UINT32* pValueSize
    ) = 0;

    virtual HRESULT GetMetaDataKeys(
        _In_ UINT16 flags,
        _Out_opt_bytecapcount_(*pBufferSize) _Post_ _NullNull_terminated_ wchar_t* pBuffer,
        _Inout_ UINT32* pBufferSize
    ) = 0;

    virtual HRESULT GetBinaryMetaData(
        _Inout_opt_ UINT16* pFlags,
        _In_ const GUID& key,
        _Out_opt_bytecapcount_(*pValueSize) void* pValue,
        _Inout_ UINT32* pValueSize
    ) = 0;

    virtual HRESULT GetBinaryMetaDataKeys(
        _In_ UINT16 flags,
        _Out_opt_capcount_(*pKeyCount) GUID* pKeys,
        _Inout_ UINT32* pKeyCount
    ) = 0;

    virtual HRESULT GetStreamMetaData(
        _In_ const GUID& streamType,
        _Inout_opt_ UINT16* pFlags,
        _In_z_ const wchar_t* key,
        _Out_opt_z_bytecapcount_(*pValueSize) wchar_t* value,
        _Inout_ UINT32* pValueSize
    ) = 0;

    virtual HRESULT GetStreamMetaDataKeys(
        _In_ const GUID& streamType,
        _In_ UINT16 flags,
        _Out_opt_bytecapcount_(*pBufferSize) _Post_ _NullNull_terminated_ wchar_t* pBuffer,
        _Inout_ UINT32* pBufferSize
    ) = 0;

    virtual HRESULT GetStreamBinaryMetaData(
        _In_ const GUID& streamType,
        _Inout_opt_ UINT16* pFlags,
        _In_ const GUID& key,
        _Out_opt_bytecapcount_(*pValueSize) void* pValue,
        _Inout_ UINT32* pValueSize
    ) = 0;

    virtual HRESULT GetStreamBinaryMetaDataKeys(
        _In_ const GUID& streamType,
        _In_ UINT16 flags,
        _Out_opt_capcount_(*pKeyCount) GUID* pKeys,
        _Inout_ UINT32* pKeyCount
    ) = 0;

    virtual HRESULT SetInOutPoints(
        UINT64 inPoint,
        UINT64 outPoint
    ) = 0;

    virtual HRESULT GetInOutPoints(
        _Out_opt_ UINT64* pInPoint,
        _Out_opt_ UINT64* pOutPoint
    ) = 0;

    virtual HRESULT SetLoopCount(
        UINT32 loopCount // number of times to loop. loopCount = 1 means play twice.
    ) = 0;

    virtual UINT32 GetLoopCount() = 0;

    virtual UINT32 GetCurrentLoopCount() = 0;
};


XSINTERFACE("{9C8EA496-E678-4F4D-A724-4F9CDF83007E}")
IXStudioAsyncResult : public IUnknown
{
    virtual void* GetContext() = 0;
    virtual HANDLE GetWaitHandle() = 0;
    virtual bool IsCompleted() = 0;
    virtual HRESULT GetResult() = 0;
};


XSINTERFACE("{E782A043-360D-4414-B437-F1EFA3CCB8BE}")
IXStudioTitleClient : public IUnknown
{
    virtual HRESULT AddStream(
        _In_ UINT32 flags, // see XSTUDIO_STREAM_FLAG_*
        _In_ const GUID& streamType,
        _In_z_ const wchar_t* typeName,
        _In_ UINT32 indexBlobSize
    ) = 0;

    virtual HRESULT RemoveStream(
        _In_ const GUID& streamType
    ) = 0;

    virtual bool IsProducing() = 0;
    virtual bool IsConsuming() = 0;

    virtual HRESULT WriteEvent(
        _In_ const GUID& streamType,
        _In_ UINT64 tick,
        _In_bytecount_(indexBlobSize) const void* pIndexBlob,
        _In_ UINT32 indexBlobSize,
        _In_count_(dataCount) const XStudioBufferAndSizeConst* pData,
        _In_ UINT32 dataCount
    ) = 0;

    virtual HRESULT BeginWriteEvent(
        _In_ const GUID& streamType,
        _In_ UINT64 tick,
        _In_bytecount_(indexBlobSize) const void* pIndexBlob,
        _In_ UINT32 indexBlobSize,
        _In_count_(dataCount) const XStudioBufferAndSizeConst* pData,
        _In_ UINT32 dataCount,
        _Out_ IXStudioAsyncResult** ppAsyncResult
    ) = 0;

    virtual HRESULT GetNextEvent(UINT32 timeoutMilliseconds, _Out_ IXStudioEvent** ppEvent) = 0;

    virtual HRESULT SetStreamMetaData(
        _In_ const GUID& streamType,
        _In_ UINT16 flags,
        _In_z_ const wchar_t* key,
        _In_z_ const wchar_t* value
    ) = 0;

    virtual HRESULT SetStreamBinaryMetaData(
        _In_ const GUID& streamType,
        _In_ UINT16 flags,
        _In_ const GUID& key,
        _In_bytecount_(valueSize) const void* pValue,
        _In_ UINT32 valueSize
    ) = 0;
};


XSINTERFACE("{E93127CF-0E01-4BD6-9276-0A0EC14F5DB6}")
IXStudioSession : public IUnknown
{
    // Connect to the devkit service at the specified hostname / address.
    // Returns E_XSTUDIO_INVALID_OPERATION if called on the devkit.
    virtual HRESULT Connect(_In_z_ const wchar_t* address) = 0;

    // Disconnect from the devkit service.
    // Returns E_XSTUDIO_INVALID_OPERATION if called on the devkit.
    virtual HRESULT Disconnect() = 0;

    // Gets the state of the connection to the devkit service.
    // Returns E_XSTUDIO_INVALID_OPERATION if called on the devkit.
    virtual HRESULT GetConnectionStatus() = 0;

    // Used for doing a recording of Nui streams to a file.
    virtual HRESULT CreateRecording(
        _In_ XSTUDIO_LOCATION fileLocation,
        _In_z_ const wchar_t* filePath,
        _In_count_(streamTypeCount) const GUID* pStreamTypes,
        _In_ UINT32 streamTypeCount,
        _Outptr_ IXStudioRecording** ppRecording
    ) = 0;

    // Used for doing a playback from a file to Nui
    virtual HRESULT CreatePlayback(
        _In_ XSTUDIO_LOCATION fileLocation,
        _In_z_ const wchar_t* filePath,
        _In_count_(streamTypeCount) const GUID* pStreamTypes,
        _In_ UINT32 streamTypeCount,
        _Outptr_ IXStudioPlayback** ppPlayback
    ) = 0;

    // Used to iterate the contents of a file
    virtual HRESULT CreateFileIterator(
        _In_ XSTUDIO_LOCATION location,
        _In_z_ const wchar_t* filePath,
        _In_count_(streamTypeCount) const GUID* pStreamTypes,
        _In_ UINT32 streamTypeCount,
        _Outptr_ IXStudioFileIterator** ppIterator
    ) = 0;

    virtual HRESULT CreateTitleClient(
        _In_z_ const wchar_t* titleName,
        _Out_ IXStudioTitleClient** ppTitleClient
    ) = 0;
};


// Converts XStudio Ticks to seconds as a double.
// Makes formatting ticks easy.
double XStudioTicksToSeconds(UINT64 ticks);


// Xbox: Creates an out-of-process connection to the service
// PC: Creates the PC service
HRESULT XStudioCreateSession(_Outptr_ IXStudioSession** ppSession);


// Gets the current real-time XStudio Tick.
// The tick frequency is fixed at XSTUDIO_TICKS_PER_SECOND.
UINT64 XStudioGetCurrentTick();


const GUID XSTUDIO_STREAM_TYPE_NUI_DEPTH = {0x0a3914d6, 0x3b16, 0x11e1, {0xaa, 0xc3, 0x00, 0x1e, 0x4f, 0xd5, 0x8c, 0x0f}};
const GUID XSTUDIO_STREAM_TYPE_NUI_IR = {0x0a3914d7, 0x3b16, 0x11e1, {0xaa, 0xc3, 0x00, 0x1e, 0x4f, 0xd5, 0x8c, 0x0f}};
const GUID XSTUDIO_STREAM_TYPE_NUI_LONG_EXPOSURE_IR = { 0x7e06d98e, 0xd271, 0x4a1f, { 0x9b, 0xfd, 0x66, 0x48, 0xa7, 0x0, 0xdb, 0x75 } }; // {7E06D98E-D271-4A1F-9BFD-6648A700DB75}
//const GUID XSTUDIO_STREAM_TYPE_NUI_BODY_FRAME = {0x0a3914e0, 0x3b16, 0x11e1, {0xaa, 0xc3, 0x00, 0x1e, 0x4f, 0xd5, 0x8c, 0x0f}};
//const GUID XSTUDIO_STREAM_TYPE_NUI_BODY_FRAME = {0x567abd3b, 0xa1e, 0x4925, {0x81, 0xa3, 0xb8, 0x59, 0xcf, 0xe9, 0xb2, 0xed}};
//const GUID XSTUDIO_STREAM_TYPE_NUI_BODY_FRAME = {0x945c768d, 0xcdfb, 0x4280, {0x89, 0xe1, 0x13, 0xfd, 0x98, 0xe5, 0xd1, 0x9f}};
//const GUID XSTUDIO_STREAM_TYPE_NUI_BODY_FRAME = {0x513DCF82, 0x4E53, 0x6CDD, { 0xB5, 0xFC, 0x9A, 0x81, 0xC4, 0xBE, 0xDA, 0xE3}};
//const GUID XSTUDIO_STREAM_TYPE_NUI_BODY_FRAME = {0x163FB53D, 0x407E, 0x905F, { 0x37, 0x03, 0xC7, 0xBC, 0x00, 0x4E, 0x58, 0xAB}};
//const GUID XSTUDIO_STREAM_TYPE_NUI_BODY_FRAME = {0x5B666203, 0xD440, 0x4DD4, { 0x88, 0x74, 0xD1, 0xCF, 0xB5, 0x84, 0xA1, 0x78}};
//const GUID XSTUDIO_STREAM_TYPE_NUI_BODY_FRAME = {0x8CF0BB32, 0x4CB8, 0xC855, { 0xE1, 0x58, 0x97, 0xAF, 0x44, 0x78, 0xCF, 0x49}};
//const GUID XSTUDIO_STREAM_TYPE_NUI_BODY_FRAME = {0x62D275E1, 0x46AB, 0x60A3, { 0xD7, 0xEF, 0x54, 0xBC, 0x0F, 0xD5, 0xFA, 0x5F}};
const GUID XSTUDIO_STREAM_TYPE_NUI_BODY_FRAME = {0XA0C45179, 0X5168, 0X4875, {0XA7, 0X5C, 0XF8, 0XF1, 0X76, 0XF, 0X63, 0X7C}};
const GUID XSTUDIO_STREAM_TYPE_NUI_COMPRESSED_COLOR = { 0x0a3914dc, 0x3b16, 0x11e1, {0xaa, 0xc3, 0x00, 0x1e, 0x4f, 0xd5, 0x8c, 0x0f}}; // 0a3914dc-3b16-11e1-aac3-001e4fd58c0f
const GUID XSTUDIO_STREAM_TYPE_NUI_RAW_IR = {0x0a3914e2, 0x3b16, 0x11e1, {0xaa, 0xc3, 0x00, 0x1e, 0x4f, 0xd5, 0x8c, 0x0f}};
const GUID XSTUDIO_STREAM_TYPE_NUI_SYSTEM_AUDIO = {0x9ea644f5, 0x3639, 0x42bc, {0xb3, 0x25, 0xd2, 0xd4, 0x2c, 0xd7, 0x9b, 0x15}}; // {9EA644F5-3639-42BC-B325-D2D42CD79B15}
const GUID XSTUDIO_STREAM_TYPE_NUI_TITLE_AUDIO = {0x787c7abd, 0x9f6e, 0x4a85, {0x8d, 0x67, 0x63, 0x65, 0xff, 0x80, 0xcc, 0x69}}; // {787C7ABD-9F6E-4A85-8D67-6365FF80CC69}


const GUID XSTUDIO_DEFAULT_NUI_RECORDING_STREAMS[] = {
    XSTUDIO_STREAM_TYPE_NUI_DEPTH,
    XSTUDIO_STREAM_TYPE_NUI_IR,
    XSTUDIO_STREAM_TYPE_NUI_BODY_FRAME,
};

const GUID XSTUDIO_DEFAULT_NUI_PLAYBACK_STREAMS[] = {
    XSTUDIO_STREAM_TYPE_NUI_DEPTH,
    XSTUDIO_STREAM_TYPE_NUI_IR,
};


HRESULT WINAPI XStudioGetNuiFrameInfo(
    UINT32 frameSourceType,  // cast a FrameSourceTypes enum to UINT32
    UINT64 relativeTimeDuration,  // frame->RelativeTime.Duration
    _Out_opt_ UINT64* pXStudioTick,
    _Out_opt_ UINT32* pXStudioFrameNumber
);


namespace XStudioBodyFrame {

const UINT32 NUI_BODY_COUNT = 6;
const UINT32 NUI_BODY_INVALID_TRACKING_ID = 0;

enum NUI_SKELETON_JOINT_INDEX
{
    NUI_SKELETON_JOINT_SPINE_BASE = 0,
    NUI_SKELETON_JOINT_SPINE_MID,
    NUI_SKELETON_JOINT_NECK,
    NUI_SKELETON_JOINT_HEAD,
    NUI_SKELETON_JOINT_SHOULDER_LEFT,
    NUI_SKELETON_JOINT_ELBOW_LEFT,
    NUI_SKELETON_JOINT_WRIST_LEFT,
    NUI_SKELETON_JOINT_HAND_LEFT,
    NUI_SKELETON_JOINT_SHOULDER_RIGHT,
    NUI_SKELETON_JOINT_ELBOW_RIGHT,
    NUI_SKELETON_JOINT_WRIST_RIGHT,
    NUI_SKELETON_JOINT_HAND_RIGHT,
    NUI_SKELETON_JOINT_HIP_LEFT,
    NUI_SKELETON_JOINT_KNEE_LEFT,
    NUI_SKELETON_JOINT_ANKLE_LEFT,
    NUI_SKELETON_JOINT_FOOT_LEFT,
    NUI_SKELETON_JOINT_HIP_RIGHT,
    NUI_SKELETON_JOINT_KNEE_RIGHT,
    NUI_SKELETON_JOINT_ANKLE_RIGHT,
    NUI_SKELETON_JOINT_FOOT_RIGHT,
    NUI_SKELETON_JOINT_SPINE_SHOULDER,
    NUI_SKELETON_JOINT_HAND_TIP_LEFT,
    NUI_SKELETON_JOINT_THUMB_LEFT,
    NUI_SKELETON_JOINT_HAND_TIP_RIGHT,
    NUI_SKELETON_JOINT_THUMB_RIGHT,
    NUI_SKELETON_JOINT_COUNT
};

enum NUI_SKELETON_JOINT_TRACKING_STATE
{
    NUI_SKELETON_JOINT_NOT_TRACKED = 0,
    NUI_SKELETON_JOINT_INFERRED,
    NUI_SKELETON_JOINT_TRACKED
};

enum NUI_BODY_TRACKING_STATE
{
    NUI_BODY_NOT_TRACKED = 0,
    NUI_BODY_TRACKED
};

enum NUI_EXPRESSION_FACIAL_EXPRESSION
{
    NUI_EXPRESSION_FACIAL_EXPRESSION_NEUTRAL = 0,
    NUI_EXPRESSION_FACIAL_EXPRESSION_HAPPY,
    NUI_EXPRESSION_FACIAL_EXPRESSION_COUNT
};

enum NUI_EXPRESSION_CONFIDENCE_LEVEL
{
    NUI_EXPRESSION_CONFIDENCE_LEVEL_NONE = 0,
    NUI_EXPRESSION_CONFIDENCE_LEVEL_LOW,
    NUI_EXPRESSION_CONFIDENCE_LEVEL_HIGH,
    NUI_EXPRESSION_CONFIDENCE_LEVEL_UNKNOWN,
    NUI_EXPRESSION_CONFIDENCE_LEVEL_COUNT
};

enum NUI_EXPRESSION_ACTIVITY
{
    NUI_EXPRESSION_ACTIVITY_TALKING = 0,
    NUI_EXPRESSION_ACTIVITY_EYE_LEFT_CLOSED,
    NUI_EXPRESSION_ACTIVITY_EYE_RIGHT_CLOSED,
    NUI_EXPRESSION_ACTIVITY_MOUTH_OPEN,
    NUI_EXPRESSION_ACTIVITY_MOUTH_MOVED,
    NUI_EXPRESSION_ACTIVITY_LOOKING_AWAY,
    NUI_EXPRESSION_ACTIVITY_RESERVED1,
    NUI_EXPRESSION_ACTIVITY_RESERVED2,
    NUI_EXPRESSION_ACTIVITY_RESERVED3,
    NUI_EXPRESSION_ACTIVITY_RESERVED4,
    NUI_EXPRESSION_ACTIVITY_COUNT
};

enum NUI_EXPRESSION_ENGAGEMENT_LEVEL
{
    NUI_EXPRESSION_ENGAGEMENT_LEVEL_ENGAGED = 0,
    NUI_EXPRESSION_ENGAGEMENT_LEVEL_COUNT
};

enum NUI_EXPRESSION_APPEARANCE
{
    NUI_EXPRESSION_APPEARANCE_WEARING_GLASSES = 0,
    NUI_EXPRESSION_APPEARANCE_RESERVED1,
    NUI_EXPRESSION_APPEARANCE_RESERVED2,
    NUI_EXPRESSION_APPEARANCE_RESERVED3,
    NUI_EXPRESSION_APPEARANCE_RESERVED4,
    NUI_EXPRESSION_APPEARANCE_RESERVED5,
    NUI_EXPRESSION_APPEARANCE_COUNT
};

enum NUI_EXPRESSION_TRACKING_STATE
{
    NUI_EXPRESSION_TRACKING_STATE_NOT_TRACKED = 0,
    NUI_EXPRESSION_TRACKING_STATE_TRACKED,
    NUI_EXPRESSION_TRACKING_STATE_INFERRED
};

struct NUI_EXPRESSION_DATA
{
    NUI_EXPRESSION_TRACKING_STATE TrackingState;
    NUI_EXPRESSION_CONFIDENCE_LEVEL FacialExpressions[NUI_EXPRESSION_FACIAL_EXPRESSION_COUNT];
    NUI_EXPRESSION_CONFIDENCE_LEVEL Activities[NUI_EXPRESSION_ACTIVITY_COUNT];
    NUI_EXPRESSION_CONFIDENCE_LEVEL EngagementLevels[NUI_EXPRESSION_ENGAGEMENT_LEVEL_COUNT];
    NUI_EXPRESSION_CONFIDENCE_LEVEL Appearance[NUI_EXPRESSION_APPEARANCE_COUNT];
};

enum NUI_HAND_HANDEDNESS
{
    NUI_HAND_LEFT = 0,
    NUI_HAND_RIGHT,

    NUI_HAND_HANDEDNESS_COUNT
};

enum NUI_HAND_CONFIDENCE
{
    NUI_HAND_CONFIDENCE_NONE = 0,
    NUI_HAND_CONFIDENCE_LOW,
    NUI_HAND_CONFIDENCE_HIGH,

    NUI_HAND_CONFIDENCE_COUNT
};

enum NUI_HAND_TRACKING_STATE
{
    NUI_HAND_TRACKING_STATE_NOT_TRACKED = 0,
    NUI_HAND_TRACKING_STATE_INFERRED,
    NUI_HAND_TRACKING_STATE_TRACKED,

    NUI_HAND_TRACKING_STATE_COUNT
};

enum NUI_HAND_STATE
{
    NUI_HAND_OPEN = 0,
    NUI_HAND_CLOSED,
    NUI_HAND_LASSO,

    NUI_HAND_UNKNOWN,
    NUI_HAND_STATE_COUNT
};

struct NUI_HAND_DATA
{
    NUI_HAND_STATE HandState;
    NUI_HAND_TRACKING_STATE HandTrackingState;
    NUI_HAND_CONFIDENCE HandConfidence;
};

enum NUI_LEAN_TRACKING_STATE
{
    NUI_LEAN_NOT_TRACKED = 0,
    NUI_LEAN_TRACKED = 2
};

struct NUI_LEAN_DATA
{
    float X;
    float Y;
    UINT32  Reserved;
    NUI_LEAN_TRACKING_STATE LeanTrackingState;
};

struct NUI_BODY_DATA
{
    __declspec(align(16)) DirectX::XMVECTOR SkeletonJointPositions[NUI_SKELETON_JOINT_COUNT];
    __declspec(align(16)) DirectX::XMVECTOR SkeletonJointOrientations[NUI_SKELETON_JOINT_COUNT];
    NUI_SKELETON_JOINT_TRACKING_STATE SkeletonJointPositionTrackingStates[NUI_SKELETON_JOINT_COUNT];
    NUI_EXPRESSION_DATA ExpressionData;
    NUI_HAND_DATA HandData[NUI_HAND_HANDEDNESS_COUNT];
    UINT64 TrackingID;
    NUI_BODY_TRACKING_STATE TrackingState;
    NUI_LEAN_DATA LeanData;
    UINT32 QualityFlags;
};

struct NUI_BODY_FRAME
{
    __declspec(align(16)) DirectX::XMVECTOR FloorClipPlane;
    __declspec(align(16)) DirectX::XMVECTOR Up;
    NUI_BODY_DATA BodyData[NUI_BODY_COUNT];
    UINT32 QualityFlags;
};


} // namespace XStudioBodyFrame



} // namespace XStudio
} // namespace Tools
} // namespace Xbox
} // namespace Microsoft
