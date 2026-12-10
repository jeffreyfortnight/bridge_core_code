// Copyright(C) Microsoft Corporation. All rights reserved
// Dedicated to the memory of our dear friend and colleague, Chad Heinemann (1981 - 2020)
#pragma once

#include <stdint.h>

#pragma pack(push)
#pragma pack(1)

#define FACILITY_XDSP 0xAC8
#define XDSPERROR(n) MAKE_HRESULT(SEVERITY_ERROR, FACILITY_XDSP, n)

#define XDSP_E_QUEUE_FULL                                   XDSPERROR(0x10A0)
#define XDSP_E_PENDING_RESULTS                              XDSPERROR(0x10A1)
#define XDSP_E_NO_DEVICE_RESOURCES                          XDSPERROR(0x10A2)
#define XDSP_E_DEVICE_FATAL_ERROR                           XDSPERROR(0x10A3)
#define XDSP_E_NOT_ALL_HANDLES_DEACTIVATED                  XDSPERROR(0x10A4)
#define XDSP_E_MAX_CLIENTS_EXCEEDED                         XDSPERROR(0x10A5)
#define XDSP_E_MAX_AGGREGATE_IMPULSE_RESPONSE_EXCEEDED      XDSPERROR(0x10A6)
#define XDSP_E_INVALID_IMPULSE_RESPONSE_LENGTH              XDSPERROR(0x10A7)

enum class XDspProcessType : uint32_t
{
    None = 0,                                // Invalid processing type
    Convolution = 1,                         // Convolution of a signal with an impulse response
    ForwardFourierTransform = 2,             // Forward Fast Fourier Transform
    InverseFourierTransform = 3,             // Inverse Fast Fourier Transform
};

enum class XDspActivationOptions : uint32_t
{
    None = 0,                                // No options are set
    Deinterleaved = 2,                       // When set, the input data provided must be deinterleaved. Output data will be deinterleaved. This should only be used
                                             // if XDspActivationParameters::channelCount is equal to 2.
    EnablePolarFormat = 4,                   // Enable frequency domain polar format for ForwardFourierTransform output or InverseFourierTransform input. Default is Cartesian format.
                                             // This flag should not be used with Convolution.
    StereoImpulseResponse = 8,               // Treat the impulse response as stereo deinterleaved data. This should be only used if XDspActivationParameters::channelCount
                                             // is equal to 2, otherwise the impulse response will be treated as mono.
                                             // If this is not set and the channel count is 2, the mono impulse response will be applied to both the channles.
};
DEFINE_ENUM_FLAG_OPERATORS(XDspActivationOptions);

typedef struct XDspActivationParameters
{
    XDspProcessType type;                    // For each activation, there is only one valid processing type.
                                             // For example, if forward and inverse FFT are required, two XDSP streams must be activated one for each type

    XDspActivationOptions options;           // Activation Options

    uint32_t blockFrameCount;                // Number of frames per input and output block of data that would be passed to XDSP via XDspSubmitCommand. This value must be a power of two.
                                             // 512, 1024 are the supported values for XDspProcessType::Convolution
                                             // 512, 1024, 2048 are the supported values for XDspProcessType::ForwardFourierTransform and XDspProcessType::InverseFourierTransform

    uint32_t channelCount;                   // 1 for Mono input stream, or 2 for Stereo input stream for XDspProcessType::Convolution. This should always be set to 1 for XDspProcessType::ForwardFourierTransform and 
                                             // XDspProcessType::InverseFourierTransform

    uint32_t impulseResponseLengthInFloats;  // Impulse Response length in float(s) that will be used during XDspProcessType::Convolution processing.
                                             // For XDspProcessType::ForwardFourierTransform and XDspProcessType::InverseFourierTransform this parameter must be zero.

    float*   impulseResponse;                // Buffer of length (impulseResponseLengthInFloats * sizeof(float)) bytes that hold the impulse response as a series of complex float values
                                             // (pair of real and imaginary values). This means that the buffer will have (impulseResponseLengthInFloats / 2) number of complex float value pairs.
                                             // The buffer length must be (impulseResponseLengthInFloats * sizeof(float) * channelCount) bytes, if XDspActivationOptions::StereoImpulseResponse is set and
                                             // XDspActivationParameters::channelCount is equal to 2.
                                             // For XDspProcessType::ForwardFourierTransform and XDspProcessType::InverseFourierTransform this parameter must be set to nullptr.
                                             // This buffer need not be from the baseBuffer registered by XDspConnect().
} XDspActivationParameters;

typedef struct XDspCommand
{
    float beginScale;                        // Default value is 1.0. This parameter is only used for XDspProcessType::Convolution processing.
    float endScale;                          // Default value is 1.0. This parameter is only used for XDspProcessType::Convolution processing.
                                             // If neither beginScale nor endScale are 1.0, then all the output frames will be scaled according to the following formula:
                                             // outputBlockBuffer[i] = outputBlockBuffer[i] * (XDspCommand::beginScale + (i * step))
                                             // where step = (XDspCommand::endScale - XDspCommand::beginScale) / XDspActivationParameters::blockFrameCount

    float* inputBlockBuffer;                 // Input buffer to hold one input block of frames of XDspActivationParameters::blockFrameCount that will be passed to XDspSubmitCommand.
                                             // This buffer must be part of the memory registered by XDspConnect. It must also be 16-byte aligned.

    float* outputBlockBuffer;                     // Output buffer to hold one output block of frames of XDspActivationParameters::blockFrameCount that the processing engine will write to
                                             // this buffer must be part of the memory registered by XDspConnect. It must also be 16-byte aligned.

    float* blockBufferMultiplier;            // A buffer to hold one block of XDspActivationParameters::blockFrameCount frames that will be passed to XDspSubmitCommand.
                                             // If this parameter is not NULL, then frame in this buffer will be multiplied by the corresponding frame in inputBlockBuffer.
                                             // This parameter must be used with ForwardFourierTransform only.
                                             // This buffer must be part of the memory registered by XDspConnect. It must also be 16-byte aligned.
} XDspCommand;

typedef struct XDspStatus
{
    uint32_t lastSubmittedCommandSequence;   // Last command sequence that has been ingested by XDspSubmitCommand.
                                             // This value will be larger than zero if one or more commands have been submitted, otherwise zero.

    uint32_t lastProcessedCommandSequence;   // Last command sequence that has been processed by the hardware and ready to be consumed by the caller.
                                             // This value will be larger than zero if one or more commands have been processed by XDSP, otherwise zero.
                                             // This value may be greater than XDspStatus::firstFailedCommandSequence

    uint32_t firstFailedCommandSequence;     // First Command sequence that XDSP failed to process. If this value is zero, it means no failure.
                                             // If this value is greater than zero, it means there is a failure in processing the command associated with this sequence number,
                                             // and the XDspStatus::result error code will indicate the type of failure.

    HRESULT result;                          // If XDspStatus::firstFailedCommandSequence is not S_OK, then this parameter value represents the error code of the failure,
                                             // otherwise it is S_OK
} XDspStatus;

#pragma pack(pop)

typedef struct XDSPClient* XDspClientHandle;
typedef struct XDSPStream* XDspStreamHandle;

// XDspConnect()
// Establishes a connection with the hardware server, creates an XDSP client instance, and allocates the necessary resources for processing.
//
// If the call succeeds, the baseBuffer can be used by the caller to pass input data and retrieve the output data of the stream via
// XDspCommand parameters.
//
// aggregateImpulseResponseInSeconds must be set to a value larger than zero if convolution streams will be activated. It represents the overall
// duration of all the individual impulse responses duration that will be activated simultaneously.
// This function must be called before activating XDSP streams, to register one large memory chunk enough to hold multiple complete audio streams, and multiple output 
// buffers for all the XDSP streams that will be activated via XDspActivate().
// This memory is allocated by the caller and should be atleast 64KB. If this call succeeds, all XDSP streams can access any part of this memory chunk.
// This memory should be allocated via XMemAlloc() with these attributes: XALLOC_MEMTYPE_PHYSICAL_CACHEABLE, XALLOC_PAGESIZE_64KB, XALLOC_ALIGNMENT_64K
// These attributes should be set using MAKE_XALLOC_ATTRIBUTES().
// An example of this is as follows:
//                  static const ULONGLONG XMemAllocAttributes = MAKE_XALLOC_ATTRIBUTES(allocatorId,
//                      0,
//                      XALLOC_MEMTYPE_PHYSICAL_CACHEABLE,
//                      XALLOC_PAGESIZE_64KB,
//                      XALLOC_ALIGNMENT_64K,
//                      FALSE);
//
//
// allocatorId in the above example should be replaced with the correct allocator id used by the title.
//
// It is up to the caller to partition and recycle baseBuffer to hold different different input streams and output buffers for multiple streams. The 
// impulseResponse need not be from this baseBuffer and it can be from any memory allocated by the caller.
// The memory pointed to by baseBuffer should not be freed until XDspConnect is called.
// All memory pointers that are passed to XDSP API must be 16-byte aligned.
// If the call succeeds, a valid XDspClientHandle will be returned to be used with XDspActivate and XDspDisconnect calls.
STDAPI XDspConnect(
    _In_ float* baseBuffer,
    _In_ uint32_t baseBufferLength,
    _In_ uint32_t aggregateImpulseResponseInSeconds,
    _Outptr_ XDspClientHandle* handle);

// XDspConnectWithMaximumStreamLimit 
// Establish a connection with the hardware server, create an XDSP client instance, and allocate the necessary resources for processing.
// This is similar to XDspConnect API except that it takes two additional parameters which helps reduce the overall memory used by the API.
//
// baseBuffer: Points to memory allocated by the caller using XMemAlloc with XALLOC_MEMTYPE_PHYSICAL_CACHEABLE, XALLOC_PAGESIZE_64KB, 
// XALLOC_ALIGNMENT_64K attributes. This memory is used for the input, output and envelope parameter buffers for all the audio streams activated
// for this XDspConnect. The memory is mapped to the device address space so that the hardware can access this memory. It is up to the caller to
// partition and recycle baseBuffer to hold different input streams and output buffers for multiple streams.
//
// baseBufferLength: size of the baseBuffer in bytes. 
//
// aggregateImpulseResponseInSeconds: Represents the overall duration of all the individual impulse responses duration that will be activated
// simultaneously. It must be set to a value larger than zero for XDspProcessType::Convolution, otherwise, it must be zero.
//
// maximumStreamCount: Maximum number of streams that can be active at any given point in time for this XDspClientHandle. XDspActivate returns
// XDSP_E_NO_DEVICE_RESOURCES if this count is exceeded. 
//
// maximumChannelCount: can be either 1 (for mono streams) or 2 (for stereo streams). This API returns E_INVALIDARG if anything else is used.
//
// handle: pointer to the XDspClientHandle is returned if the call succeeds or nullptr if the call fails. This handle is used in XDspActivate
// calls to activate streams. The handle is closed using XDspDisconnect call.
//
// If the call succeeds, the baseBuffer can be used by the caller to pass input data, envelope parameters and retrieve the output data of the
// stream.
//
// All memory pointers that are passed to XDSP API must be 16-byte aligned.
STDAPI XDspConnectWithMaximumStreamLimit(
    _In_ float* baseBuffer,
    _In_ uint32_t baseBufferLength,
    _In_ uint32_t aggregateImpulseResponseInSeconds,
    _In_ uint32_t maximumStreamCount,
    _In_ uint32_t maximumChannelCount,
    _Outptr_ XDspClientHandle * handle);

// XDspDisconnect()
// Disconnects from the hardware server and releases all resources allocated during XDspConnect().
// All XDSP streams must be deactivated successfully before calling this function. baseBuffer memory that was passed to XDspConnect()
// may be freed after calling XDspDisconnect().
// It returns XDSP_E_NOT_ALL_HANDLES_DEACTIVATED if not all streams have been deactivated before calling this function.
STDAPI XDspDisconnect(
    _In_ XDspClientHandle handle);

// XDspActivate()
// Activates an XDSP stream by acquiring a free processing resource from the pool. This call is quick as it acquires resources from the pool instead of allocating them.
//
// The caller must specify an XDspProcessType for the XDSP stream to perform. An instance of XDSP stream can work with one processing type only during its lifetime.
// To perform two or more different processing types, two or more XDSP stream instances must be instantiated.
//
// Inside the XDspActivationParameters, the caller must specify the following:
//   - Activation options
//   - Number of frames that will be processed in each command, i.e. the input and output number of frames
//   - Number of channels of the stream. Only mono and stereo input streams are supported.
//   - For Convolution processing type, the length of the impulse response in floats.
//   - For Convolution processing type, the impulse response as frequency domain values.
// If the call succeeds, a valid XDspStreamHandle will be returned to be used with other calls: XDspSubmitCommand, XDspDeactivate for this stream.
// Also, if this call succeeds, a pointer to XDspStatus will be returned that can be used to check the status of the submitted commands.
// This should be used to determine the latest command that has been processed and whether the results from the submitted commands are ready to be consumed.
// XDspStatus also has the sequence number of the last command that was submitted to the hardware and the sequence number of the first failed command for
// the XDSP stream that it represents. In case of convolution processing, the caller may free the impulse response memory after this call returns.
STDAPI XDspActivate(
    _In_ XDspClientHandle clientHandle,
    _In_ XDspActivationParameters* params,
    _Outptr_ XDspStatus** status,
    _Outptr_ XDspStreamHandle* streamHandle);

// XDspDeactivate()
// Deactivates an XDSP stream and returns its processing resources that were acquired in XDspActivate() to the pool.
// This call fails if not all submitted commands are processed.
// It returns XDSP_E_PENDING_RESULTS if the hardware is not done processing all the submitted commands for this stream. The caller should wait for all commands
// to complete and pick up the results before deactivating a stream. Failure to do so can result in undesired behavior.
STDAPI XDspDeactivate(
    _In_ XDspStreamHandle handle);

// XDspSubmitCommand()
// Submits one command to the hardware for a given XDSP stream. This call will be fast as it will not allocate resources or process data and just sends the command to the hardware server.
// This call will return XDSP_E_QUEUE_FULL if the stream and hardware server reach its max processing capacity.
//
// This call also takes a pointer to uint32_t to return a command sequence value, commandSequence, to track when the command result is ready later.
// This number represents the total number of commands that have been submitted successfully since the session started and after XDspActivate() was called.
// This number is one for the first command and is incremented by one for each successful XDspSubmitCommand() call after that.
//
// If the hardware server is in a bad state, XDspSubmitCommand() will return XDSP_E_DEVICE_FATAL_ERROR error.
// At this point, no more commands can be submitted for the XDSP stream that is in a failed state. XDspStatus for the stream will also indicate the same error.
// The affected XDSP stream should wait for all submitted commands to be processed by the hardware by checking the XDspStatus and it should be deactivated using XDspDeactivate()
// once all the commands are processed.
// Other XDSP streams will not be affected and hardware will continue to process their commands.
STDAPI XDspSubmitCommand(
    _In_ XDspStreamHandle handle,
    _In_ XDspCommand* command,
    _Out_ uint32_t* commandSequence);

// XDspSubmitCommandWithEnvelope() 
// This API is similar to the XDspSubmitCommand where it submits one command to the hardware except that it takes an additional parameter envelopeBuffer that
// contains a gain value for each block of the impulse response filter. These gain values are applied to the impulse response during convolution.
//  
// handle: XDspStreamHandle returned by XDspActivate call. 
// 
// command: pointer to XDspCommand which contains input, output buffers and other parameters.
// 
// envelopeBuffer: This should point to an array of gain values in float to apply on the impulse response when performing convolution. The caller should keep
// calling this API with a valid pointer to the envelope buffer to keep the envelope until the envelope is no longer needed. When envelope is no longer needed,
// the caller should call either XDspSubmitCommand or XDspSubmitCommandWithEnvelope with a nullptr for the envelopeBuffer.
// To switch to using a different envelope, when a current envelope is in progress, the caller should use a different envelopeBuffer as the current envelopeBuffer
// could still be in use by the hardware.
// This option is only applicable for XDspProcessType::Convolution. When used on other processing types, this parameter is ignored.
//
// This buffer must be part of the memory registered by XDspConnect or XDspConnectWithMaximumStreamLimit and should be 16 byte aligned. This buffer is
// used by the hardware and cannot be modified or freed until all the commands using this  buffer are complete and responses have been picked up.
// The count of gain values in envelope buffer should be at least the number of blocks in the impulse response filter and is calculated as follows.
// In case of a stereo impulse response, note that the XDspActivationParameters::impulseResponseLengthInFloats is the length of the impulse response
// filter for each channel. The envelopeSize below is the size of the envelope buffer in number of gain values for each channel.
// IRLengthInComplexValues = XDspActivationParameters::impulseResponseLengthInFloats/2;
// IRLengthInBlocks = IRLengthInComplexValues/ XDspActivationParameters::blockFrameCount;
// envelopeSize = ((IRLengthInBlocks * sizeof(float) + 15) & ~(0xF)) / sizeof(float);
//
// This buffer follows the size of the impulse response. For stereo impulse response, the gain values for the entire left channel are followed by the gain
// values for the entire right channel in the same way as the left channel impulse response is followed by the right channel impulse response.
// For a mono impulse response, the same gain values are applied to both the left and right channels of a stereo input signal.
//
// The memory pointed to by envelopeBuffer shouldn’t be updated or reused until all commands using this buffer are complete and responses have been picked up.
// 
// commandSequence: This number represents the total number of commands that have been submitted successfully for the current stream and can
// be used to track how many commands are pending with the hardware. 
// 
// If the hardware is in a failed state, XDspSubmitCommandWithEnvelope() will return XDSP_E_DEVICE_FATAL_ERROR error code. When this happens, all
// streams should be deactivated using XDspDeactivate and XDspDisconnect should be called to disconnect from the hardware.
STDAPI XDspSubmitCommandWithEnvelope(
    _In_ XDspStreamHandle handle,
    _In_ XDspCommand* command,
    _In_opt_ float* envelopeBuffer,
    _In_ uint32_t* commandSequence);

