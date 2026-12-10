---
author: M-Stahl
title: "SHAPE overview"
description: "Provides an overview of the design and the main components (including mix buffers and the DMA, EQCOMP, FLTVOL, XMA, and PCM control blocks) of the Scalable Hardware Audio Processing Engine (SHAPE) hardware."
ms.assetid: bb885d53-c322-a3ac-eeb5-102d6be1c478
kindex:
- Audio Control Processor (ACP), SHAPE overview
- SHAPE overview
- SHAPE
- Scalable Hardware Audio Processing Engine
ms.author: algren
ms.topic: article
edited: 07/03/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# Overview of SHAPE 
   
  
A key component of the Xbox One audio system is the Scalable Hardware Audio Processing Engine (SHAPE), which does the following:
* Efficiently performs commonly used audio functions by using fixed-function hardware blocks: XMA, Sample Rate Convertor (SRC), equalizer and compression, and filter volume
* Provides a programmable, embedded Audio Control Processor (ACP) to control these blocks  
   
  
The following are available for high-speed operation and to minimize traffic on the main memory bus. 
* A Direct Memory Access (DMA) process for accessing system memory
* Special internal memory, called *mix buffers*  

  A mix buffer is a block of memory that stores one full audio frame of data. SHAPE hardware typically reads from one or two mix buffers and writes to an output mix buffer. There are a few exceptions to this general process, such as XMA decoding and the DMA and SRC blocks.  
   
  
Many titles don't implement flowgraphs directly. `XAudio2` and audio middleware implement SHAPE components implicitly. However, constructing flowgraphs provides the greatest flexibility and access to the audio-acceleration capabilities of the Xbox One console.   
   
  
This topic provides an overview of the SHAPE hardware and the function blocks.  
   
   *  [Control flow](#ID4EAB)  
   *  [DMA](#ID4EWC)  
   *  [XMA](#ID4EYD)  
   *  [PCM](#ID4EFE)  
   *  [Sample Rate Convertor (SRC) block](#ID4EOE)  
   *  [Equalization and compression](#ID4ECF)  
   *  [Filter/volume block (FLTVOL)](#ID4EBH)  
   *  [Mix buffers](#ID4EYH)  
   *  [Overflow, magnitude, and saturation](#ID4ELAAC)  
   *  [SHAPE queues](#ID4EDDAC)  
   *  [Programming considerations](#ID4EMDAC)  

 
<a id="ID4EAB"></a>

   

## Control flow  
   
  
The following is a typical control flow for audio processing.  
   
1. A compressed XMA audio data file is loaded into main system memory.  

2. The XMA decoder block decodes a portion of the XMA data into Pulse Code Modulation (PCM) data. This stores the output in an XMA decode buffer in system memory.  

3. The SRC block reads the PCM samples from the XMA decode buffer and performs the necessary sample rate conversion and pitch shifting. This allows audio data of an arbitrary sampling rate to be brought into the SHAPE accelerator blocks. The SRC block outputs audio data that's running at the fixed rate of 48 KHz to an internal mix buffer.  

4. Any additional SHAPE processing and the reading and writing to temporary mix buffers is now performed. The processing is controlled by the ACP, which itself is driven by the application through the ACP API that's described in this documentation set. The processing includes equalization, compression, filter scaling, and volume scaling.  

5. The final stage, called *Speaker Output Accumulation*, is where speaker mix buffers collect and mix the samples from multiple sound sources for playback. Optional global audio effects can be processed at this stage.  

   
  
An alternative process can be used for more arbitrary processing to be performed by the main application CPU. The first three steps are identical to those previously described.  
   
1. A compressed XMA audio data file is loaded into main system memory.  

1. The XMA decoder block decodes a portion of the XMA data into PCM data, storing the output in an XMA decode buffer in system memory.  

1. The SRC block reads the PCM samples from the XMA decode buffer and performs the necessary sample rate conversion and pitch shifting. This allows audio data of an arbitrary sampling rate to be brought into the SHAPE accelerator blocks. The SRC block outputs audio data that's running at the fixed rate of 48 KHz to an internal mix buffer.    

1. At this step, the process flow diverges. The DMA system is used to transfer one or more mix buffers to main system memory.  

1. The application CPU performs any required signal processing on the buffer in main memory.  

1. The DMA system is used to transfer the processed audio data from the main memory buffer into a temporary mix buffer. After this step, the process is identical to that described previously.  

1. Any additional SHAPE processing and the reading and writing to temporary mix buffers is now performed. The processing is controlled by the ACP, which itself is driven by the application through the ACP API described in this documentation set. The processing includes equalization, compression, filter scaling, and volume scaling.   


2. The final stage, Speaker Output Accumulation, is where speaker mix buffers collect and mix the samples from multiple sound sources for playback. Optional global audio effects can be processed at this stage.  

   
  
The individual SHAPE blocks are controlled by two main software elements&mdash;contexts and the execution list. The contexts, which are stored in main memory, keep the state and provide control for the processing elements within the specific SHAPE hardware blocks. Initially, they're generated by the CPU, but they can be updated by either the CPU or the SHAPE ACP. The contexts are read into the SHAPE subsystem with each audio frame as needed by the individual hardware blocks. With an audio frame size of 128 samples and a sampling rate of 48 KHz, contexts are swapped at a rate of 375 Hz per audio channel.  
   
  
The execution list consists of meta commands processed by the SHAPE audio processor. Because the processor is programmable and flexible, the format and function of the execution list is flexible. Some meta commands have implicit data, and others have explicit arguments. The meta commands also specify the location from which the specific SHAPE hardware blocks get their input and to which they write output by using mix buffers, which are allocated by the hardware. The list of commands sent to the SHAPE hardware for processing is referred to as a *flowgraph* and is described in the [Overview of ACP](acp-overview.md). Figure 1 shows the four SHAPE accelerator blocks and their interaction with the other major components.  
   
  
**Figure 1.  The four SHAPE accelerator blocks and their interaction with the other major components.**  
![Four SHAPE accelerator blocks](shape_blocks.png)  
<a id="ID4EWC"></a>

   

## DMA  
   
  
The Direct Memory Access (DMA) system supports read/write functionality with automatic conversion of float-to-integer and integer-to-float. The DMA system uses circular buffers that contain de-interleaved samples in 128-sample blocks.   

  
The DMA processor allows the SHAPE engine to send data from mix buffers to main system memory and to retrieve data from main system memory into the mix buffers, for further processing. DMA is performed per block. One audio frame of data is transferred at a time. To facilitate block-interleaved data, a skip value specifies the number of audio frame blocks in system memory that are to be skipped (from the base address) when samples are read or written. For this reason, multichannel streams require one DMA context per channel.   
   
  
Audio data samples are always read and written as 32-bit values, either as integers or floats, and as specified in the DMA context `FloatConvert` flag. To help reduce the amount of data bandwidth, the direction of the DMA (read or write) is specified in the DMA command rather than in the DMA context. The DMA engine has no signal processing but can convert floats to integers and integers to floats. This allows the application CPU to process data samples in floating-point format.   
   
  
To calculate the size of a DMA buffer, use the following formula.  
   
```cpp
fullBufferSizeInBytes = 128 * 4 * numChannels * numFrames  
```
   
  
The read and write pointers are incremented as follows.  
   
```cpp
readPointer = (readPointer + 1) % numFrames  
```
   
```cpp
writePointer = (writePointer + 1) % numFrames  
```
   
  
Addresses within the audio buffer are calculated as follows.  
   
```cpp
readAddress = audioBuffer + (128 * 4 * ((readPointer * numChannels) + channel))  
```
   
```cpp
writeAddress = audioBuffer + (128 * 4 * ((writePointer * numChannels) + channel))  
```
   
  
For example, if a DMA buffer contains three frames and four channels, the buffer will be organized as shown in figure 2, with each channel block containing 128 contiguous samples.  
   
  
**Figure 2.  A DMA buffer.**  
![Audio DMA buffer](audio_dma_buffer.png)   
  
Because the SHAPE clock is independent of the CPU clock, latency can be a factor. Hardware-to-software and software-to-hardware transitions incur a 2.66 MS latency. When you synchronize critical code and use multiple transitions for certain sounds, consider implementing a CPU clock-based delay to synchronize the sound rendering. In addition, consider developing latency-tolerant submixes to help reduce the CPU use.   
  
<a id="ID4EYD"></a>

   

## XMA  
   
  
The XMA format supports mono, stereo, and interleaved multichannel sound with variable bit rates and compression. Several improvements have been made over the Xbox&nbsp;360 implementation of XMA, including an increase in the clock rate (with a 40 percent improvement in the pitch shifting capabilities, for example) and an increase in the voice count from 320 to 512.   
   
  
The XMA decoder block decodes a portion of the XMA data in main memory and returns the PCM data to an XMA decode buffer in main memory. The XMA decoder block is identical to the Xbox&nbsp;360 XMA decoder block except for minor, state-related enhancements for interfacing with other SHAPE components.  
   
  
The XMA decoder register block has been augmented with the state information that's related to the decoded output for each voice. Five bits per XMA context specify the amount of audio data that remains unconsumed in the PCM output buffer. These registers are implemented inside the XMA decoder block. This always makes them available for determining whether there are enough samples to lock the context for the SRC without reading main memory.   
   
> [!NOTE]
> xWMA is not supported by SHAPE but is supported by using `XAudio2`.  
  
<a id="ID4EFE"></a>

   

## PCM  
   
  
Linear Pulse Code Modulation (PCM) supports up to 7.1 surround sound at 48 KHz. The ACP will downmix if the sound system of the user is, for example, 5.1 surround sound or stereo. S/PDIF output will be supported.  
   
  
Support is also available for linear and circular PCM buffers that contain 16-bit mono or stereo integers, 32-bit mono floats, or 32-bit mono integers (24 bits left justified, or 32 bits with the lower 8 bits masked off).   
  
<a id="ID4EOE"></a>

   

## Sample Rate Convertor (SRC) block  
   
  
The SRC block performs integer-based sample rate conversion and writes the output data to the mix buffers. SRC is typically used for emulation of musical instruments, conversion of input samples to an octave lower or higher than that of the source, and for Doppler and other effects. 

From system memory, the SRC block reads either 32-bit floating-point PCM data or the 16-bit, 24-bit, or 32-bit fixed-point data. For input data, the block can take either the output of the XMA hardware decoder or the data maintained by software.

Because it's tightly integrated with the XMA decoder, the SRC block can determine whether the number of samples of decoded PCM data in the XMA decode buffer is sufficient for creating and completing an audio frame of samples without reading main memory. 

SRC operates in mono or stereo mode. The PCM data is read from memory and converted to a common 24-bit, fixed-point format for sample rate conversion. The output is written to either one or two mix buffers, depending on the mode. 

Stereo data is stored in memory as an interleaved stream of 16-bit data. The left channel is in the least significant 16 bits of each 32-bit word, and the right channel is in the most significant 16 bits. Also in stereo mode, the PCM data is read and simultaneously de-interleaved. The left channel data (sample 0,2,4,6...) is processed and output to one mix buffer. The right channel data (sample 1,3,5,7...) is written to a second mix buffer. Figure 3 shows sample rate conversion modes.  
   
  
**Figure 3.  Sample rate conversion modes.**  
![Sample rate conversion modes](src_modes.png)   
  

The input to the SRC block can be at any sampling rate that doesn't exceed 384 KHz minus epsilon. However, the output will be at a constant rate of 48 KHz. Epsilon is the small delta between the requested integer values and the floating-point values that are used by the hardware.   
   
  
SHAPE can process up to 512 channels (any mix of mono and stereo) of SRC per audio frame.   
   
  
SRC supports linear and polyphase interpolation, mono and stereo, and a resampling range from 1:16, or four octaves down, to 3.99:1, or nearly two octaves up.  
  
<a id="ID4ECF"></a>

   

## Equalization and compression  
   
  
The compressor limits the dynamic range of the signal by monitoring the level of input and creating a dynamic gain value. The compressor then uses the gain value as a multiplier of the signal, scaling it appropriately, according to the current level of the input signal. In other words, the compressor is an automatic volume control that's constantly monitoring the input signal and adjusting itself.   
   
  
The compressor acts only on signals that exceed a specific threshold. Signals under the threshold pass through unaltered. Threshold is set by the application as part of the EQComp context data. A programmable control in the context is used to perform compression or expansion.  
   
  
The compressor alters the sound data according to a parameter that specifies the ratio of incoming level to outgoing level. The ratio represents the extent of attenuation to be performed on the incoming signal if it exceeds the threshold. Examples are as follows.
* At 2:1, for every 2 dB over the threshold, the compressor outputs 1 dB over the threshold level. 
* At 1:1, the compressor is essentially off.

The ratio is set by the application as part of the context data. The following diagram (figure 4) shows the effect of the compressor on an input signal. Below the threshold, the output is equal to the input. Above the threshold, the compressor reduces the output by an amount specified by the ratio&mdash;approximately by 2:1.   
   
  
**Figure 4.  The input/output volume curve.**  
![Input/output volume curve](eqcomp_threshold.png)   
  
The `attack` and `release` parameters specify how quickly the compressor is activated; that is, how long does it take to fully attenuate, by the amount specified by the ratio, the sounds that exceed the threshold. `Attack` and `release` are specified in milliseconds and correspond to how quickly the compressor is to vary the output gain in response to a signal that exceeds the threshold or falls below it. These adjustments can be linear or log based. 

The following diagram (figure 5) shows how the output level you want isn't achieved until the input has exceeded the threshold for the time specified by `attack`. The diagram also shows how the input and output return to unity only after the input is under the threshold for the time specified by `release`. 
   
  
   
  
**Figure 5.  The attack/release timing.**  
![Attack/release timing](eqcomp_attack.png)   
  
The input is then multiplied by the current output gain. That first multiplication performs the actual compression&mdash;namely, scaling of the signal through a time-varying function according to the input amplitude. 

There's one additional gain scaling, which is the final step. *Makeup gain* is an unchanging value that's set by the application. Because compression, particularly at low thresholds, might result in a signal of relatively low gain, the makeup gain is used to bring the signal back into a usable range.   
   
  
One additional parameter in the compressor is `RMS`. In normal mode, the input level is instantaneous and calculated for every sample. In `RMS` mode, a running average (an approximation of the `RMS` value) is kept over the previous 128 samples. The running average is used as the input level rather than the absolute level of the current input sample.   
   
  
The EQ/Compressor-Expander block contains two separate processing units in series: a three-band programmable equalizer and a dynamic-range compressor (figure 6). The block is used to control the frequency and dynamic range of sounds, and it takes input from one or two mix buffers. 
* One input is the audio signal to be processed.
* The second input, called *sidechain*, is the optional control signal used to determine the audio compression.   
   
  
The equalizer has fully programmable coefficients. The software can completely control the equalizer's transfer function.  
   
  
**Figure 6.  The equalizer is implemented as three serial biquad filters, designated as A, B, and C.**  
![Three biquad filters](eqcomp_biquad.png)   
  
Each biquad filter implements the following equation, where *x* is the input, *y* is the output, and *a1*, *a2*, *b0*, *b1*, and *b2* are the coefficients. The coefficients can be accessed in a [SHAPE_EQCOMP_CONTEXT](../reference\audio\shapeeqcompcontext\structs/shape_eqcomp_context.md) structure.  
   
```
y[n] = (b0/a0)*x[n] + (b1/a0)*x[n-1] + (b2/a0)*x[n-2] - (a1/a0)*y[n-1] - (a2/a0)*y[n-2]  
```
   
  
Typically, when equalization is performed on a sound, areas of a certain frequency are either cut or boosted. No problems arise when frequencies are cut (attenuated): the output signal will be at a level equal to or lower than that of the input. When frequencies are boosted, however, a corresponding increase often occurs in the peak-to-peak dynamic range of the signal. For example, boosting the lows by 6 dB results in an output gain higher than that of the input. If the input signal was already full scale (&ndash;0 dBFS), the output is certain to exceed the maximum.   
 
For this reason, the dynamic range within the three cascaded biquad EQ sections maintains additional 8 bits of precision to the left of the binary point, so s.23 input format becomes s8.23 during EQ processing. The additional range allows each EQ stage to provide a gain boost without saturating the audio output in most instances. However, under maximum input conditions and with a maximum gain of +18 dB applied over all three stages, saturating the third stage will be possible, in which case the hardware would detect this peak overflow event.  
   
  
The filter coefficients of each biquad (b0, b1, b2, a1, and a2) are 24-bit integers. This allows for a coefficient range of up to +/&ndash; 7.998, which is suitable for providing coefficients for the types of filters allowed, a frequency range of 20 Hz to 18 KHz, and a gain range of &ndash;18 dB to 18 dB.   
   
  
The Compressor-Expander can be operated in one of three sidechain modes.  
   
  
* In Normal mode (figure 7), there's a single audio input from a mix buffer. The input is fed through the equalizer where it's subsequently processed by the compressor and output to a mix buffer.  
   
  
   **Figure 7.  Normal mode.**  
   ![Normal mode](eqcomp_normal.png)   
  
* In Internal mode (figure 8), the input signal is fed directly into the audio input of the compressor, and it's split and sent to the equalizer. From the equalizer, it's sent to the sidechain input of the compressor.   
   
  
   **Figure 8.  Internal mode.**  
   ![Internal mode](eqcomp_internal.png)   
  
* In External mode (figure 9), two separate input signals are used from two separate mix buffers. The input signal is fed through the equalizer and into the audio input of the compression block. The sidechain input signal is fed directly into the sidechain input of the compressor.  
   
  
   **Figure 9.  External mode.**  
   ![External mode](eqcomp_external.png)   
  
SHAPE can process up to 512 EQCOMP contexts per audio frame.  
  
<a id="ID4EBH"></a>

   

## Filter/volume block (FLTVOL) 
   
  
FLTVOL is used to do the following:<br>
* Model the occlusion of sounds going around or through an object<br>
* Distribute the energy of sound to multiple speakers, to model the direction in which sound arrives.   
  
FLTVOL takes a single channel of input data from a mix buffer, filters and volume-scales it, and then writes the output to a mix buffer. Typically, several Filter/Volume controls are used to generate a one-in, multi-out pan, such as a surround-sound pan. The panner is typically used for taking a sound and performing *n*-speaker panning and one or more reverb effects. Using the State Variable filter, a title can easily create enhanced distance effects and I3DL2-style occlusion and obstruction effects.    
  
By its nature, the State Variable filter might create resonances that would cause intermediate values to exceed 1.0 or &ndash;1.0. To mitigate the issues created by saturation of intermediate values, FLTVOL has a programmable amount of headroom scaling applied to the incoming signal and then compensated for upon output. Scaling is achieved by arithmetically right-shifting the data by a certain number of bits. The headroom field of the context specifies the number of bits (0, 1, 2, or 3) of the right shift received by the incoming signal prior to FLTVOL processing. For example, if a headroom value of *3* is specified, the State Variable filter can maintain an extra three bits (18 dB) of headroom for internally created resonances and overflow.   
   
  
Shifting the incoming data to the right will necessarily reduce precision at the low end. The bottom headroom bits of the incoming audio signal are lost forever. Therefore, if internal saturation has occurred in the State Variable filter, specify the headroom bits as non-zero only. To do so, check the value of the Internal Overflow bit in the FLTVOL context. If the original source data is 16 bits (for example, if the original source data is XMA), the headroom bits can usually be set to their maximum  of *3* without a noticeable change in sound because the lower-order bits are zero-padded anyway.   
   
  
Implementation of the flexible State Variable filter also allows for resonant filtering to be applied to a voice to help create interesting audio effects and variation. To provide a smooth transition between entry and exit set-points, the filter parameters and volume attributes are gradually adjusted per sample. The FLTVOL block is implemented as a Chamberlin filter, which provides three modes: High-pass, Low-pass, and Band-pass with a variable Q (bandwidth) control. The parameters for the Chamberlin filter are calculated as follows.   
   
```
f := 2*Sin( ( PI * FC )/FS)  

q := 1/Q, where Q ranges from .5 to 5  
```
   
  
The `f` and `q` parameters are calculated by software outside the SHAPE block. When a coefficient is updated, it's ramped to the new value over the course of one audio frame. Control bits are used to determine which output (band reject, High-pass, Band-pass, or Low-pass) is to be used as the final output of the FLTVOL block.   
   
  
The context data for each channel or stream is stored in system memory. Though performance is limited to 2560 48-KHz simultaneous streams (which means SHAPE can process up to 2560 FLTVOL contexts per audio frame), the number of contexts addressable in memory is larger, to simplify the scenarios of stream reuse.  
   
  
The filtering behavior is designed to be identical to that of `XAudio2`.  
  
<a id="ID4EYH"></a>

   

## Mix buffers  
   
  
Mix buffers serve three main purposes.  
   
   *  Mix buffers act as a final mixing destination for each speaker output for the system (or an individual player). When each sound is processed, its subsequent output is mixed into these buffers.  
   
   *  Mix buffers act as temporary storage locations when buffers of audio data are passed between hardware blocks.  
   
   *  In conjunction with the DMA engine, mix buffers serve as a mechanism for passing data from the SHAPE hardware and audio subsystem up to the main system 
 as well as for passing data from main system memory back to the SHAPE hardware and audio subsystem.  

   
  
The SHAPE system makes extensive use of mix buffers. There can be as many as 8192 concurrent virtual mix buffers (with IDs from 0 to 8191) rendering to 128 physical channels. Mixing can be performed by using hardware accumulators and without requiring DMA to and from memory. Mix buffers support metering and clipping.  
  
<a id="ID4ELAAC"></a>

   

## Overflow, magnitude, and saturation  
   
  
In a title audio engine, managing headroom can be very difficult. For this reason, each SHAPE block maintains the state associated with signal overhead and gain. Each block other than SRC maintains a flag that indicates if internal saturation has occurred during processing.   
   
  
In addition to the internal saturation flag, each hardware block also maintains two four-bit numbers that represent the magnitude of the output of the hardware block. The magnitude is calculated by determining the peak output during the audio frame and by counting the leading zeros of the absolute value of the peak. One four-bit number is maintained with the persistent peak magnitude, and the other is reset by the hardware for every audio frame.   
   
  
In addition to monitoring the peak magnitude of each individual hardware block, the peak magnitude of the mix buffers is also maintained. When the output of a hardware block is added to a mix buffer, the peak magnitude is calculated in the same manner&mdash;by counting the leading zeros. Each hardware block state maintains an additional pair of four-bit peak magnitude values. These values represent the peak magnitude of the mix buffer after the output of the hardware block has been accumulated into the mix buffer. One four-bit number represents the ongoing, persistent peak magnitude. The other is updated for every audio frame. The peak magnitude values are saved in the context of the SHAPE blocks, even though what's being represented is the mix buffer state.   
   
  
Peak magnitude is encoded according to the following table (coded in the ShapeHardwareContexts.h file).  
   

| Binary Value| Description| 
| --- | --- | 
| B'0000| Saturation: A value from a calculation of an output overflowed the signed 24-bit range and was replaced with the nearest extreme. Specifically, a value greater than 8,388,607 (0x7F_FFFF) was replaced with 8,388,607. Alternatively, a value less than &ndash;8,388,608 (0x80_0000) was replaced with &ndash;8,388,608. | 
| B'0001| The absolute value of the peak was greater than MAX >> 1 (0x3F_FFFF).| 
| B'0010| The absolute value of the peak was greater than MAX >> 2 (0x1F_FFFF).| 
| B'0011| The absolute value of the peak was greater than MAX >> 3.| 
| B'0100| The absolute value of the peak was greater than MAX >> 4.| 
| B'0101| The absolute value of the peak was greater than MAX >> 5.| 
| B'0110 to B'1101| Similarly to the scenarios previously described, the absolute value of the peak was greater than MAX >> 6 to 13.| 
| B'1110| The absolute value of the peak was greater than MAX >> 14.| 
| B'1111| The absolute value of the peak was less than or equal to MAX >> 14.| 

   
  
To help manage overhead and to avoid overflow and saturation, in addition to fine-grained gain settings, a 0-to-7&ndash;bit right shift may be performed on the output of a hardware block prior to the accumulation into the output mix buffer. This is designated in the context of each SHAPE hardware block.   
  
<a id="ID4EDDAC"></a>

   

## SHAPE queues  
   
  
The SHAPE audio processor manages two queues that help reduce system hardware and app hardware interlocks.

1. The Command and Control Queue (CCQ) is used to give the SHAPE audio processor a series of commands to execute whenever it can&mdash;usually when it completes the processing of the current audio frame. The SHAPE Execution List is read once for every audio frame output. However, the CCQ will be read and executed only once. 
   
   The CCQ is the mechanism for having the CPU update any block context data on an audio frame boundary without requiring a hardware interlock with the SHAPE hardware. Examples of this include supplying more bit-stream data for the XMA block, updating context parameters for various blocks, and pointing to a new execution list. This is usually done while the audio processing flowgraph is changed.   
   
  
2. The Status and Reporting Queue (SRQ) is used by the SHAPE audio processor to report to the CPU various events that don't require real-time responses. Examples include updating of bit-stream buffer consumption, errors, warnings and flags, debug data, performance data, and status information.   
  
<a id="ID4EMDAC"></a>

   

## Programming considerations  
   
  
Programming directly to the SHAPE hardware is enabled through the `IACPHAL` interface. However, the process of preparing audio data for the SHAPE hardware is complex. Many utility methods, structures, and enumerations are provided. These utilities provide all or most of the methods that are needed to control the SHAPE hardware. The Microsoft Game Development Kit (GDK) includes source code for these utilities for the rare cases where amending the code is necessary to handle certain kinds of data.  
   
  
The only header file to be explicitly included in your project is *acphal.h*, which references all utility header files. All utility functions reference the `NO_SHAPE_CONTEXT_VALIDATION` macro. If this macro is defined, all validations will be omitted. This will be useful for final retail builds.   
   
  
For more details about sharing SHAPE and XMA resources with instances of `XAudio2`, see the Remarks section of the [XAudio2Create](/windows/desktop/api/xaudio2/nf-xaudio2-xaudio2create) function.   

 
  
For more details about all utility methods, see [ACP overview](acp-overview.md).   
 
<a id="ID4EDEAC"></a>

   

### Persistent and non-persistent flowgraphs  
   
  
You can submit flowgraphs to be processed as persistent or non-persistent. Persistent flowgraphs are processed and remain resident so that their processing is repeated in the next frame after the read and write pointers have advanced and after other context information is updated. Use persistent flowgraphs for either of the following scenarios.   
   
   *  Highly complex flowgraphs, which require a significant amount of CPU processing to reassemble each frame  
   *  Highly static flowgraphs, which have the same number and configuration of voices for an extended period  

   
  
Use non-persistent flowgraphs for any of the following scenarios.   
   
   *  Voice topologies are changing frequently.  
   *  The processing cadence of your title's audio software engine is detached from the SHAPE hardware; that is, it's not a multiple of 2.667 MS.  
   *  You want to run audio processing faster than real time, where you submit graphs to be consumed as quickly as they are available.  

  
<a id="ID4E6EAC"></a>

   

### Debugging issues  
   
  
When you develop flowgraphs, registering for messages will help debug any issues that might occur. Specifically, use the `NumMessages` parameter of [Connect](../reference\audio\acphal\interfaces\IAcpHal\methods/iacphal_connect.md). The messaging system provides rich feedback on a variety of issues, including invalid flowgraphs (`ACP_FLOWGRAPH_TERMINATED_REASON_INVALID_GRAPH`), blocked commands, and frame-outs caused when you attempt to perform more processing than the hardware's frame size of 2.667 MS allows. Before shipping a title, verify that flowgraph processing is consistently successful by observing the `ACP_MESSAGE_TYPE_FLOWGRAPH_COMPLETED` messages for each submitted flowgraph.   
   
   *  [Missed messages](#ID4ENFAC)  
   *  [Frame-outs](#ID4E1FAC)  
   *  [Blocked commands](#ID4EBGAC)  
   *  [Synchronization issues](#ID4ENIAC)  

 
<a id="ID4ENFAC"></a>

   

#### Missed messages  
   
  
If you use ACP messages to drive the engine state, and if you handle many messages, you should examine the `droppedMessageCount` field of [ACP_MESSAGE](../reference\audio\acphal\structs/acp_message.md) during development. A non-zero value of the field indicates that the message queue was full and messages had to be dropped. In this scenario, consider servicing the queue faster and making it larger.   
  
<a id="ID4E1FAC"></a>

   

#### Frame-outs  
   
  
There are many reasons a flowgraph might not be completed before the end of an audio frame (2.667 MS) is encountered, for example, processing of too many flowgraphs or processing of a badly structured flowgraph. This incomplete flowgraph will result in an `ACP_FLOWGRAPH_TERMINATED_TIME_EXCEEDED` message for persistent flowgraphs, and these persistent flowgraphs will be incomplete. By contrast, a non-persistent flowgraph isn't constrained in this way and will run until it's completed, even across frames.   
  
<a id="ID4EBGAC"></a>

   

#### Blocked commands  
   
   
  
SRC and DMA commands might get reported as blocked (`ACP_MESSAGE_TYPE_SRC_BLOCKED`, `ACP_MESSAGE_TYPE_DMA_BLOCKED`) in several scenarios as shown in the following table.  
   

| Command type| Blocking scenario| 
| --- | --- | --- | --- | 
| XMA SRC| The associated XMA context has a parser error or no source data. The error is `SHAPE_XMA_ERROR_STATUS_READ_BUFFER_INVALID_VALIDBUFFER_CURRBUF_IS_0` &#124; `SHAPE_XMA_ERROR_STATUS_FRAME_CROSSES_BOUNDARY_INTO_INVALID_READ_BUFFER_VALIDBUFFER_CURRBUF_IS_0` &#124; `SHAPE_XMA_ERROR_STATUS_FRAME_CROSSES_BOTH_READ_BUFFER_BOUNDARIES`. XMA SRC won't block based on a lack of decoded data.| 
| PCM SRC| Associated PCM context is `SHAPE_PCM_MODE_CIRCULAR`, and there is no source data.| 
| Read (DMA from mix buffer)| DMA buffer is full.| 
| Write (DMA to mix buffer)| DMA buffer is empty.| 

   
  
After commands are determined to be blocked (which occurs both before they are added to a SHAPE queue for processing, and at runtime), they are removed from the graph, which might lead to dropped audio. During development, use blocked commands as the first place to look for improvements in the handling of flowgraphs. Also, before shipping, make sure that your title prevents commands from being blocked at all.  
   
  
You can prevent the blocking of DMA commands by ensuring that your audio buffer is sufficiently large and that data is streamed at regular intervals in relation to the buffer size. For example, if you're streaming four hardware frames at a time, ensure some multiple of those frames (at least double-buffered at eight) are in the buffer so that the hardware can write ahead of the read pointer of the title. Alternatively, you could enforce emptying of the buffer before submitting the next flowgraph: consume, update the DMA read pointer, and then submit the flowgraph.   
   
  
SRC commands have three modes.  
   
   *  `SHAPE_SRC_COMMAND_TYPE_START` is used for nearly all SRC commands in a flowgraph. Perform normal processing and expect more audio data to follow the current flowgraph.  
   *  `SHAPE_SRC_COMMAND_TYPE_STOP_IMMEDIATE` is used to immediately stop processing the source XMA or PCM data. The SRC will output a zeroed buffer for this frame.   
   *  `SHAPE_SRC_COMMAND_TYPE_STOP_END` is used to indicate the last packet of a voice.   

   
  
If the last packet of a voice isn't submitted with `STOP_END` or `STOP_IMMEDIATE`, the SRC command won't be completed, which will cause the active flowgraph to stall. A persistent flowgraph will terminate at the end of the audio frame, and a non-persistent flowgraph will never be completed.  
  
<a id="ID4ENIAC"></a>

   

#### Synchronization issues  
   
  
Synchronization issues might arise if you don't respect the SHAPE hardware's consumption practices for contexts and commands. While your titles retain full access to ACP-allocated memory, take care not to modify a context structure while it's in use. You can use [SubmitCommand](../reference\audio\acphal\interfaces\IAcpHal\methods/iacphal_submitcommand.md) to submit commands to occur at a specific frame, at the beginning of the next frame, or as soon as possible.   
   
  
> [!NOTE]
> The "as soon as possible" scenario is still asynchronous from any title CPU processing. Some commands might not be completed immediately, such as if a context is in the middle of a non-interruptible operation. Wait for an `ACP_MESSAGE_TYPE_COMMAND_COMPLETED` to verify that a command has been truly processed.  
     
  
For more information, see [Getting into SHAPE: Best practices for audio flowgraph construction](./best-practices-audio-flowgraph-construction.md).


