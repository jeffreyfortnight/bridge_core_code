// Copyright(C) Microsoft Corporation. All rights reserved
// Dedicated to the memory of our dear friend and colleague, Chad Heinemann (1981 - 2020)
#pragma once

#include <stdint.h>

#pragma pack(push)
#pragma pack(1)

// Object type for XMemAlloc allocations made by XAPU
#define OBJECT_TYPE_XAPU 0xA

#define FACILITY_XAPU 0xAC8
#define XAPUERROR(n) MAKE_HRESULT(SEVERITY_ERROR, FACILITY_XAPU, n)

#define XAPU_E_QUEUE_FULL                   XAPUERROR(0x1000)
#define XAPU_E_PENDING_RESULTS              XAPUERROR(0x1001)
#define XAPU_E_INVALID_COMMAND              XAPUERROR(0x1002)
#define XAPU_E_INVALID_STREAM_INDEX         XAPUERROR(0x1003)
#define XAPU_E_NO_DEVICE_RESOURCES          XAPUERROR(0x1004)
#define XAPU_E_ALREADY_ACTIVE               XAPUERROR(0x1005)
#define XAPU_E_BUFFER_TOO_SMALL             XAPUERROR(0x1006)
#define XAPU_E_PROCESSING_ERROR             XAPUERROR(0x1007)
#define XAPU_E_BAD_OPUS_PACKET              XAPUERROR(0x1008)

#define XAPU_E_DEVICE_FAULT                 XAPUERROR(0x1050)
#define XAPU_E_DEVICE_TIMEOUT               XAPUERROR(0x1051)
#define XAPU_E_DEVICE_FATAL_ERROR           XAPUERROR(0x1052)

#define XAPU_DEFAULT_PITCH_RAMP_RATE        0.000022888671875f

// Defines the processing types that will be performed by XAPU client(s)
enum class XApuProcessType : uint32_t
{
    None = 0,                  // Invalid process type
    DecodeOpus = 1,            // Decode Opus stream(s). Input stream(s) can be CELT, SILK or Hybrid. Only Mono and Stereo streams of 2.5 (CELT only), 5 (CELT only), 10 or 20 milliseconds packet durations at 48000 sample rate are supported.
    DecodeConvertOpus = 2,     // Decode and Samplerate Convert of Opus stream(s). The input stream can be CELT, SILK or Hybrid. Only Mono and Stereo streams of 2.5 (CELT only), 5 (CELT only), 10 or 20 milliseconds packet durations at 48000
                               // sample rate are supported.
    ConvertPCM = 3,            // Samplerate Convert of uncompressed PCM float (32-bit), mono and stereo stream(s) at 48000 sample rate.
};

// Define the command types that will be performed on a single stream 
enum class XApuCommandType : uint32_t
{
    None = 0,                  // Invalid command Type.
    Activate = 1,              // Activates and initializes a single stream for processing .
    Deactivate = 2,            // Deactivates and releases single stream resources.
    Process = 3,               // Processes single stream input data to generate an output.
    Notify = 4,                // Not used
    Reset = 5,                 // Resets a single stream decode and/or convert engines to its original activated state.
                               // This command will put the decoder and converter in their original state activation by using the same original activation parameters like channelCount and startPitch.
                               // It is up to the caller to use XApuCommandType::Reset or not during seeking, looping or splicing two streams, but when used the caller must submit preroll data to avoid the
                               // transient effect in the output.
};

// Define options for different command types
enum class XApuCommandOptions : uint32_t
{
    None = 0,                  // No options are set
    SignalOnCompletion = 1,    // This flag can be applied to all command types and when set, XApuConnectOutputParameters::resultReadyEvent is signaled when the result of the command is ready
                               // To use this flag, the caller must set XApuConnectOptions::EnableResultReadyEvent in XApuConnect()
                               // Please look at XApuConnectOutputParameters::resultReadyEvent description
    Flush = 2,                 // Release output data if available without waiting for more input data. This flag works with the XApuProcessType::Process only, otherwise it will be ignored
                               // This flag can be used with XApuProcessType::DecodeConvertOpus and XApuProcessType::ConvertPCM only
    Decoder = 4,               // When set it will reset the decoder in XApuProcessType::DecodeConvertOpus processing mode only. This flag works with XApuCommandType::Reset only, otherwise it will be ignored
                               // This flag can be used to reset the decoder only in a decode-convert case during seeking.
                               // It is up to the caller to use XApuCommandType::Reset with XApuCommandOptions::Decoder flag during seeking, looping or splicing two streams, but when used the caller must submit
                               // preroll data to avoid the transient effect in the output.
};
DEFINE_ENUM_FLAG_OPERATORS(XApuCommandOptions);

// Defines the current state of the processing engine
enum class XApuStateOptions : uint32_t
{
    None = 0,                  // No options are set
    OutputReady = 1,           // Used for XApuProcessType::ConvertPCM and XApuProcessType::DecodeConvertOpus only
    NeedMoreInput = 2,         // Used for XApuProcessType::ConvertPCM and XApuProcessType::DecodeConvertOpus only
    MoreOutputAvailable = 4,   // Used for XApuProcessType::ConvertPCM and XApuProcessType::DecodeConvertOpus only
    OutputSaturation = 8,      // Used for XApuProcessType::ConvertPCM and XApuProcessType::DecodeConvertOpus only
};
DEFINE_ENUM_FLAG_OPERATORS(XApuStateOptions);

// Defines the connect options
enum class XApuConnectOptions : uint32_t
{
    None = 0,                            // No options are set
    DisableFifoOrdering = 1,             // By default, the order of the output results matches the input command order. If this flag is set, the order of results might change.
                                         // For a single stream the the output results always matches the input command order.
                                         // This out of order mismatch happens to results from diffrent streams only.
                                         // If this flag is set then XApuResult(s) will be available immediately after being processed by the hardware server, otherwise the hardware
                                         // server will reorder the results which add additional latency.
    DeinterleavedInput = 2,              // When set, the input data provided must be deinterleaved. This only applies to XApuProcessType::ConvertPCM
    DeinterleavedOutput = 4,             // When set, the output decoder/converted data will be deinterleaved
    EnableResultReadyEvent = 8,          // When set, XApuConnect() will return a valid XApuConnectOutputParameters::resultReadyEvent if succeeded
};
DEFINE_ENUM_FLAG_OPERATORS(XApuConnectOptions);

// Defines the input parameters to be passed to XApuConnect
typedef struct XApuConnectInputParameters
{
    XApuProcessType processType;         // Process type that will be performed for all the streams processed by the XAPU client. A single client cannot perform more than one process type
    uint32_t maxStreamCount;             // Maximum number of streams that is expected to be activated for the XAPU client simultaneously. Min value is 1, max is 500
    uint32_t maxQueuedCommandsPerStream; // Command queue size for one stream. Min value is 1, max is 16. Total command queue size for the XAPU client is maxStreamCount * maxQueuedCommandsPerStream 
    uint32_t baseDataLength;             // The required memory allocation in bytes to process maxStreamCount streams which includes the input, output, and processing buffers.
                                         // For example, baseDataLength for DecodeOpus case of one stereo OPUS stream with 20 milliseconds packets (960 frames) can be
                                         // maximum expected input packet length in bytes plus output frame count times number of channels time size of float variable.
                                         //
                                         // For XApuProcessType::DecodeOpus the general formula is:
                                         // baseDataLength = maxStreamCount x maxQueuedCommandsPerStream x (MaxOpusPacketInBytes + (MaxFrameCountPerPacket x ChannelCount x sizeof(float))
                                         // where MaxFrameCountPerPacket should be multiple of 16
                                         //
                                         // For XApuProcessType::DecodeConvertOpus the general formula is:
                                         // baseDataLength = (maxStreamCount x maxQueuedCommandsPerStream x (MaxOpusPacketInBytes + (MaxFrameCountPerPacket x ChannelCount x sizeof(float)))
                                         //                  + (maxStreamCount x XApuDecodeConvertActivateCommand::processingBufferLength)
                                         // where MaxFrameCountPerPacket should be multiple of 16
                                         //
    uint32_t maxFrameCountPerOutput;     // This parameter defines the output duration in frame count when XAPU is running in XApuProcessType::ConvertPCM or XApuProcessType::DecodeConvertOpus types
                                         // For XApuProcessType::ConvertPCM or XApuProcessType::DecodeConvertOpus, this parameter must be set to one of the following values: 512, 1024, 256, 480 or 960.
                                         // This parameter must be set to zero for XApuProcessType::DecodeOpus
    XApuConnectOptions options;          // Connect options
} XApuConnectInputParameters;

// Defines output parameters that XApuConnect will return
typedef struct XApuConnectOutputParameters
{
    void* baseData;                  // A base virtual address of allocated system memory that can be mapped to the device space if XApuConnect() succeeded, otherwise a nullptr.
                                     // The caller should use this memory to pass input data and retrieve output data. Also, the caller must use this memory to set the processing buffer.
                                     // This buffer is 16-byte aligned and it is up to the caller how to break this memory into input, output, and processing buffers.
    HANDLE resultReadyEvent;         // A valid Win32 event handle if the XApuConnectOptions::EnableResultReadyEvent flag is set and XApuConnect() succeeded, otherwise a nullptr.
                                     // This Win32 Event handle will be signaled when the results are ready for the commands that have the XApuCommandOptions::SignalOnCompletion flag set.
                                     // This signal is running on a timer that fires every three milliseconds. It will signal once if one or more XApuResult are ready.
                                     // That is, the event will be signaled once when multiple results are ready within the three milliseconds period and all those results have
                                     // the XApuCommandOptions::SignalOnCompletion flag set.
                                     // XApuGetResultCount() should be called after the event being signaled to find out how many XApuResult(s) are ready.
                                     // It is not recommended to set XApuCommandOptions::SignalOnCompletion when multiple streams are activated on the XAPU client as it might degrade
                                     // the overall performance, instead the caller should set the SignalOnCompletion flag once for a group of commands.
                                     // For example, set SignalOnCompletion for all commands for a specific stream only and don’t set it for the other activated streams
} XApuConnectOutputParameters;

// Defines the base command parameters to be sent and received from XAPU. All other commands are expanded from this type.
typedef struct XApuCommandId
{
    XApuCommandType type;            // Command type to instruct the hardware how to process the associated data in this command
    uint32_t streamIndex;            // Index of the stream. The value should be between 0 and XApuConnectInputParameters::maxStreamCount – 1
                                     // every stream should have a unique index value and the caller is responsible for assigning this value
    uint32_t sequence;               // This value is untouched by XAPU and it up to the caller how to use it.
                                     // It can be used as a command sequence number that shall increase with time to track packets as they come out from the result queue.
                                     // XAPU will not rearrange the packets' order according to this sequence number, nor will it return an error if this number goes backwards or
                                     // if there is a gap from a previous value.
    XApuCommandOptions options;      // Command options. Some options can be applied to all command types like XApuCommandOptions::SignalOnCompletion,
                                     // others work for a specific command type like XApuCommandOptions::Flush and XApuCommandOptions::Decoder
    void* context;                   // An optional place holder for user data that XAPU will pass around internally, as is, from the enqueue command stage all the way to
                                     // the dequeue result stage.
                                     // The caller is free to pass any data that will fit within the 64-bit unsigned value such as time stamps
} XApuCommandId;

// Defines decode or decode-convert activation parameters
typedef struct XApuDecodeConvertActivateCommand
{
    XApuCommandId id;                // Specifies the base command parameters to be sent to the hardware for processing. The same XApuCommandId will be set to XApuResult::id.
    uint32_t channelCount;           // Specifies the stream channel count. Only 1 and 2 are supported for mono and stereo respectively.
    uint32_t initializeDataLength;   // Not used and should be set to zero.
    void*    initializeData;         // Not used and should be set to NULL.
    float    startPitch;             // Start pitch if converter is active. In the decode only case, this value is ignored.
    uint32_t processingBufferLength; // Length of XApuDecodeConvertActivateCommand::processingBuffer in bytes. Must be a multiple of 16 in length.
    void*    processingBuffer;       // This buffer must be 16-byte aligned.
                                     // Intermediate buffer to store uncompressed PCM float (32-bit) data for XApuProcessType::DecodeConvertOpus and XApuProcessType::ConvertPCM types
                                     // The processing buffer is carved out of XApuConnectOutputParameters::baseData and passed to XAPU through the XApuCommandType::Activate command using
                                     // XApuDecodeConvertActivateCommand::processingBuffer and XApuDecodeConvertActivateCommand::processingBufferLength arguments
                                     //
                                     // The processing buffer is necessary to store the intermediate PCM float (32-bit) data from the decoder that is not converted yet for
                                     // the XApuProcessType::DecodeConvertOpus case
                                     // For the XApuProcessType::ConvertPCM case, it will store the PCM float data from the caller that is not converted yet
                                     // Also it stroes converted data that is not ready to be out yet for both XApuProcessType::DecodeConvertOpus and XApuProcessType::ConvertPCM types.
                                     // XAPU internally divides the processing buffer into two segments; an input segment for unconverted input PCM data,
                                     // and an output segement for the converted output PCM data
                                     // The length of the input segment should always be twice the length of the opus packet duration i.e. (2 x 960 x ChannelCount x sizeof(float))
                                     // The output segment is used to store the converted data when it is less than XApuConnectInputParameters::maxFrameCountPerOutput
                                     // The output segment will not be used when XApuCommandOptions::Flush is set since XAPU will output the data even if it is less than
                                     // XApuConnectInputParameters::maxFrameCountPerOutput frames.
                                     // The length of the output segment is XApuConnectInputParameters::maxFrameCountPerOutput x ChannelCount x sizeof(float)
                                     //
                                     // XApuDecodeConvertActivateCommand::processingBufferLength is a constant number per stream and works for all pitch values from 1/8 to 8/1 and should be set as follow:
                                     //        ProcessingBufferLength = (2 x 960 x ChannelCount x sizeof(float)) + (XApuConnectInputParameters::maxFrameCountPerOutput x ChannelCount x sizeof(float))
                                     //        ChannelCount = 1 or 2
                                     //        XApuConnectInputParameters::maxFrameCountPerOutput = 1024, 512, 256, 960 or 480
} XApuDecodeConvertActivateCommand;

// Defines decode or decode-convert processing parameters
typedef struct XApuDecodeConvertCommand
{
    XApuCommandId id;                // Specifies the base command parameters to be sent to the hardware for processing. The same XApuCommandId will be set to XApuResult::id
    float    pitchRampRate;          // This is a value that will be added to or subtracted from the current pitch for each output
                                     // This value is unsigned and the Sample Rate Converter engine will automatically decide whether to add or subtract it from the current pitch depending
                                     // on the target pitch value.
                                     // By default, this value should be set to XAPU_DEFAULT_PITCH_RAMP_RATE.
    float    targetPitch;            // The target pitch for the current conversion operation. For XApuProcessType::DecodeOpus, this value is ignored.
    uint32_t firstFrameIndex;        // Specifies the index of the first frame that will be copied to the output buffer.
                                     // An audio frame in a PCM stream is a set of samples (the set contains one sample for each channel in the stream) that will play or was captured
                                     // at the same time (clock tick). Thus, the size of an audio frame is the sample size multiplied by the number of channels in the stream.
                                     // For example, the frame size for a stereo (2-channel) stream with 32-bit float samples is eight bytes.
                                     // This value should be between 0 and 960 for OPUS streams with 20 millisecond packet duration.
                                     // It should be between 0 to 480 for or OPUS streams with 10 millisecond packet duration.
                                     // By default, this value is set to zero. For preroll inputs, this value should be larger than zero.
                                     // Preroll inputs will be processed but will not produce output data.
    uint32_t frameCount;             // This parameter is required when the input data is uncompressed in XApuProcessType::ConvertPCM processing with the following constraint:
                                     //     For mono and stereo input deinterleaved PCM data, the minimum value is 4, maximum value is 960, and the value must be multiple of 4.
                                     //     For stereo input interleaved PCM data, the minimum value is 8, maximum value is 960, and the value must be multiple of 8.
                                     // For XApuProcessType::DecodeOpus, this value can be used to truncate the output frame count.
                                     // For XApuProcessType::DecodeConvertOpus, this value can used to truncate the number of decoded frames that will be passed to the converter.
                                     // If this parameter is used to truncate the last packet in a stream or a loop point, then any value between 0 and 960 can be used for OPUS streams
                                     // with 20 millisecond packet duration, or any value between 0 and 480 for or OPUS streams with 10 millisecond packet duration.
                                     // If there is a case where this parameter is required to truncate the output of a packet in the middle of the stream then, the value should be set according
                                     // to the XApuProcessType::ConvertPCM constraints above.
                                     // If no truncation is required, this parameter should be set to 0xFFFFFFFF.
                                     // For XApuProcessType::DecodeOpus and XApuProcessType::DecodeConvertOpus cases XApuDecodeConvertCommand::frameCount and XApuDecodeConvertCommand::firstFrameIndex
                                     // parameters should be used for frame accurate seeking.
                                     // An audio frame in a PCM stream is a set of samples (the set contains one sample for each channel in the stream) that will play or was captured
                                     // at the same time (clock tick). Thus, the size of an audio frame is the sample size multiplied by the number of channels in the stream.
                                     // For example, the frame size for a stereo (2-channel) stream with 32-bit float samples is eight bytes.
    uint32_t inputDataLength;        // Input data length in bytes. Must be a multiple of 16 in length.
                                     // For XApuProcessType::DecodeOpus and XApuProcessType::DecodeConvertOpus cases and per RFC 6716 (OPUS standard),
                                     // the maximum opus packet length is 1280 bytes, so this value should never exceed 1280.
                                     // For XApuProcessType::ConvertPCM case, this value must equal to XApuDecodeConvertCommand::frameCount x XApuDecodeConvertActivateCommand::channelCount x sizeof(float)
    void*    inputData;              // This buffer must be 16-byte aligned.
                                     // Pointer to input data for processing. This value should be equal to or greater than XApuConnectOutputParameters::data and less than
                                     // XApuConnectOutputParameters::data + XApuConnectInputParameters::dataLength that was returned by XApuConnect
                                     // For XApuProcessType::DecodeOpus and XApuProcessType::DecodeConvertOpus, the input data must be a single OPUS packet (SILK, CELT or Hybrid)
                                     // For XApuProcessType::ConvertPCM, the input data must be PCM float (32 bit). If the XApuConnectOptions::DeinterleavedInput flag is set, the input PCM
                                     // data must be deinterleaved.
                                     // For XApuProcessType::ConvertPCM deinterleaved input, the first channel data starts at XApuDecodeConvertCommand::inputData
                                     // and the second channel data starts at XApuDecodeConvertCommand::inputData + (XApuDecodeConvertCommand::inputDataLength / 2)
    uint32_t maxOutputDataLength;    // Length of the maximum output data in bytes. Must be a multiple of 16 in length.
                                     // should not exceed XApuConnectInputParameters::baseDataLength.
    void*    outputData;             // This buffer must be 16-byte aligned.
                                     // Pointer to hold the output PCM float (32 bit) data. This value should be equal to or greater than XApuConnectOutputParameters::data
                                     // and less than XApuConnectOutputParameters::data + XApuConnectInputParameters::baseDataLength that was returned by XApuConnect.
                                     // When the XapuConnectOptions::DeinterleavedOutput flag is set, the data will be provided deinterleaved. In each packet, the deinterleave midpoint 
                                     // will be specified as follows:
                                     // XApuProcessType::DecodeOpus:
                                     //    Left channel frames will be placed from 0 to (XapuResult::outputFrameCount-1), Right channel frames will be placed from (XapuResult::outputFrameCount) 
                                     //    to the end of the buffer
                                     // XApuProcessType::DecodeConvertOpus and XApuProcessType::ConvertPCM:
                                     //    Left channel frames will be placed from 0 to (XApuConnectInputParameters::maxFrameCountPerOutput-1)
                                     //    Right channel frames will be placed from XApuConnectInputParameters::maxFrameCountPerOutput to the end of the buffer
                                     //    This is true even if OutputFrameCount is less than maxFrameCountPerOutput. In this case, use the XApuConnectInputParameters::maxFrameCountPerOutput
                                     //    to determine the midpoint of the buffer, and XapuResult::outputFrameCount to calculate the number of frames per-channel to copy
} XApuDecodeConvertCommand;

// Defines an result returned by XAPU
typedef struct XApuResult
{
    XApuCommandId id;                // Contains the base command parameters that were submitted to and processed by XAPU.
    XApuStateOptions state;          // Flags that represent the state of the processing engine.
    uint64_t stateData;              // A placeholder for additional data based on XApuResult::state flags and used only with XApuProcessType::DecodeOpus and XApuProcessType::DecodeConvertOpus process types.
                                     // It is recommended to cast the data as uint16_t* as follows:
                                     //     uint16_t * stateData = reinterpret_cast<uint16_t *>(&result.stateData);
                                     // This will break the uint64_t value into an array of four uint16_t as follows:
                                     // stateData[0] = outputFrameCountConvertedStored      : number of frames that are converted (output of converter) and stored internally. Input data might be from this and/or previous commands
                                     // stateData[1] = inputFrameCountConvertedInThisCommand: number of input frames (input to converter) that are converted in this command. Might be from this and/or previous commands
                                     // stateData[2] =                                      : internal value
                                     // stateData[3] = inputFrameCountUnconvertedStored     : unconverted number of frames that are stored internally
    uint64_t totalExecutionTime;     // Total processing time in microseconds.
    HRESULT  errorCode;              // Error code from processing the command arguments. If the command processed successfully this parameter will be S_OK, otherwise an error code such as:
                                     //     XAPU_E_BAD_OPUS_PACKET, XAPU_E_PROCESSING_ERROR or E_INVALIDARG
    uint32_t outputFrameCount;       // Number of frames in XApuResult::outputData generated by processing the command.
                                     // An audio frame in a PCM stream is a set of samples (the set contains one sample for each channel in the stream) that will play or was captured
                                     // at the same time (clock tick). Thus, the size of an audio frame is the sample size multiplied by the number of channels in the stream.
                                     // For example, the frame size for a stereo (2-channel) stream with 32-bit float samples is eight bytes.
    uint32_t outputDataLength;       // Length of the output data in bytes. This will be less than or equal to the XApuDecodeConvertCommand::maxOutputDataLength specified in the command.
    void*    outputData;             // Pointer to the output PCM float (32-bit) data. This location will be the same as outputData specified in XApuDecodeConvertCommand::outputData.
    float    currentPitch;           // The current pitch of this result, which should be between the start pitch and target pitch. This parameter should be ignored for XApuProcessType::DecodeOpus
    uint32_t inputDataLength;        // Input data length in bytes that was passed to generate this output.
    void*    inputData;              // Pointer to the input data for processing that was passed to generate this output. Same as XApuDecodeConvertCommand::inputData.
} XApuResult;

// Defines utilization parameters
typedef struct XApuUtilization
{
    uint32_t availableStreamCount;   // The number of streams that are available to be processed by the audio hardware server.
    uint32_t maximumStreamCount;     // The maximum number of streams that can be processed by the audio hardware server.
} XApuUtilization;

#pragma pack(pop)

typedef struct XAPU* XApuHandle;

// XApuConnect()
// Establish a connection with the hardware server and allocate the necessary resources for processing.
//
// The caller must specify an XApuProcessType for the XAPU Client to perform. An instance of XAPU can work with one type of processes during its lifetime.
// To perform two or more different processes, two XAPU instances or more must be instantiated.
//
// Inside the XApuConnectInputParameters, the caller must specify the following:
//   -Maximum number of streams the XAPU is expected to process simultaneously
//   -Maximum number of queued commands for each stream
//   -Total required memory allocation for all commands and streams. This includes total allocations
//    for input, output and processing data across the maximum number of streams times queued commands per stream
//
// If the call succeeded, the XApuConnectOutputParameters::baseData parameter will point to a memory chunk that the caller should use to pass input data and retrieve the output data 
// of the streams.
// It is up to the caller to partition and recycle this memory chunk. The allocation will be freed upon a XApuDisconnect() call.
//
// XApuConnectOutputParameters::resultReadyEvent will contain a Win32 event handle when XApuConnectOptions::EnableResultReadyEvent is set.
// This handle will be closed upon a XApuDisconnect() call.
//
// It is not recommended to call XapuConnect() and XApuDisconnect() often to start and stop streams as those calls are time consuming and could also lead to resource losses
// due to memory fragmentation. Instead XapuConnect() should be called once upon initialization of the streaming session, then XApuCommandType::Activate and XApuCommandType::Deactivate should be used
// to start and stop streams during streaming. At the end of the streaming session, XApuDisconnect() should be called. This is true for all XAPU clients.
STDAPI XApuConnect(
    _In_ XApuConnectInputParameters* params,
    _Out_ XApuConnectOutputParameters* data,
    _Outptr_ XApuHandle* handle);

// XApuDisconnect()
// Disconnect from the hardware server and release all resources allocated during XApuConnect().
// This call will also free XApuConnectOutputParameters::baseData and close the XApuConnectOutputParameters::resultReadyEvent handle.
// If XApuDisconnect() is called before all the enqueued commands are processed, it will release all the resources and return this error code XAPU_E_PENDING_RESULTS.
// The caller must wait for the result of the last command being enqueued before calling XApuDisconnect(), otherwise a catastrophic failure might happen in the hardware
// which will disable other active XAPU clients.
//
// It is not recommended to call XapuConnect() and XApuDisconnect() often to start and stop streams as those calls are time consuming and could also lead to resource losses
// due to memory fragmentation. Instead XapuConnect() should be called once upon initialization of the streaming session, then XApuCommandType::Activate and XApuCommandType::Deactivate should be used
// to start and stop streams during streaming. At the end of the streaming session, XApuDisconnect() should be called. This is true for all XAPU clients.
STDAPI XApuDisconnect(
    _In_ XApuHandle handle);

// XApuEnqueueCommand()
// Submit one command to the commands queue. This call will be fast as it will not allocate resources or process data and just sends the command to the hardware server.
// This call will return XAPU_E_QUEUE_FULL if there are XApuConnectInputParameters::maxQueuedCommandsPerStream commands under processing. 
// To avoid this error, the caller must retrieve one or more result(s) via XApuDequeueResult().
// This call is thread safe, i.e. it is possible to submit commands from multiple threads, however there is no performance advantage to call it from more than one thread.
//
// This call will also take a pointer to uint32_t to return the total command count, totalCommandCount, for the current session.
// This number represents the total commands that have been submitted successfully since the session started and after XApuConnect was called.
// This number will not go back to zero.
//
// If the hardware server is in a bad state, XApuEnqueueCommand() will return XAPU_E_DEVICE_FATAL_ERROR error code.
// In this case all XAPU clients should be disconnected and reconnected again.
// If this method fails, a descriptive error code will be returned.
//
// Here is the list that maps XApuCommandType to the struct type that should be passed to XApuEnqueueCommand:
//  XApuCommandType::Activate:  : XApuDecodeConvertActivateCommand
//  XApuCommandType::Deactivate : XApuCommandId
//  XApuCommandType::Process    : XApuDecodeConvertCommand 
//  XApuCommandType::Notify     : XApuCommandId
//  XApuCommandType::Reset      : XApuCommandId
STDAPI XApuEnqueueCommand(
    _In_ XApuHandle handle,
    _In_ XApuCommandId* command,
    _Out_opt_ uint32_t* totalCommandCount);

// XApuDequeueResult()
// Retrieve one XApuResult from the results queue if available, otherwise the call will return XAPU_E_PENDING_RESULTS.
// This call will return quickly as there is very little processing done under the hood.
// This call is thread safe, however there is no performance advantage to call it from more than one thread.
//
// If the hardware server is in a bad state, XApuEnqueueCommand() will return XAPU_E_DEVICE_FATAL_ERROR error code.
// In this case all XAPU clients should be disconnected and reconnected again.
// If this method fails, a descriptive error code will be returned.
STDAPI XApuDequeueResult(
    _In_ XApuHandle handle,
    _Out_ XApuResult* commandResult);

// XApuGetResultCount()
// Returns the number of XApuResult in the results queue. If there is no command submitted, or there is no XApuResult ready the returened value will be zero,
// otherwise the returned value will be greater than zero.
// If the returned value is greater than zero, the caller must call XApuDequeueResult() for each XApuResult contained in the results queue.
//
// This method will alos take a pointer to uint32_t to return the total result count, totalResultCount, for the current session.
// This number represents the total results that have been processed since the session started and after XApuConnect was called.
// This number will be one when the first XApuDequeueResult and it will keep increasing as more commands get processed and the results become available for consumption.
// This number will not go back to zero.
STDAPI_(uint32_t) XApuGetResultCount(
    _In_ XApuHandle handle,
    _Out_opt_ uint32_t* totalResultCount);

// XApuGetUtilization()
// Get the current utilization values of the hardware server for the specified process type and number of channels.
STDAPI XApuGetUtilization(
    _In_ XApuProcessType processType,
    _In_ uint32_t channelCount,
    _Out_ XApuUtilization* utilization);
